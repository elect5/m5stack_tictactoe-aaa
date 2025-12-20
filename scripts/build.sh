#!/bin/bash
# ╔═══════════════════════════════════════════════════════════════════════════╗
# ║           HIVE MULTI-GAME PLATFORM - BUILD SCRIPT                        ║
# ║              Automated build system for M5Stack platform                  ║
# ╚═══════════════════════════════════════════════════════════════════════════╝

set -e  # Exit on any error

# Script configuration
SCRIPT_VERSION="2.0.0"
BUILD_DATE=$(date +"%Y-%m-%d %H:%M:%S")
PROJECT_NAME="Hive Multi-Game Platform"
PLATFORM="M5Stack Core2"

# Colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
PURPLE='\033[0;35m'
CYAN='\033[0;36m'
NC='\033[0m' # No Color

# Default options
ENVIRONMENT="m5stack-core2-hive"
CLEAN_BUILD=false
UPLOAD=false
MONITOR=false
VERBOSE=false
PROFILE=false
TEST=false
PACKAGE=false
HELP=false

# Directory structure
PROJECT_ROOT=$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)
BUILD_DIR="$PROJECT_ROOT/.build_cache"
FIRMWARE_DIR="$PROJECT_ROOT/.pio/build"
DIST_DIR="$PROJECT_ROOT/dist"

# Build statistics
BUILD_START_TIME=0
BUILD_END_TIME=0
BUILD_DURATION=0
PREV_BUILD_SIZE=0
CURRENT_BUILD_SIZE=0

# ╔═══════════════════════════════════════════════════════════════════════════╗
# ║                    UTILITY FUNCTIONS                                     ║
# ╚═══════════════════════════════════════════════════════════════════════════╝

print_header() {
    echo -e "${CYAN}╔═══════════════════════════════════════════════════════════════════════════╗${NC}"
    echo -e "${CYAN}║${NC} ${GREEN}$1${NC} $(printf "%*s" $((80 - ${#1} - 2)) "") ${CYAN}║${NC}"
    echo -e "${CYAN}╚═══════════════════════════════════════════════════════════════════════════╝${NC}"
}

print_info() {
    echo -e "${BLUE}ℹ️  $1${NC}"
}

print_success() {
    echo -e "${GREEN}✅ $1${NC}"
}

print_warning() {
    echo -e "${YELLOW}⚠️  $1${NC}"
}

print_error() {
    echo -e "${RED}❌ $1${NC}"
}

print_step() {
    echo -e "${PURPLE}🔧 $1${NC}"
}

check_dependencies() {
    print_step "Checking build dependencies..."

    local missing_deps=()

    # Check for PlatformIO
    if ! command -v pio &> /dev/null; then
        missing_deps+=("platformio")
    fi

    # Check for Python
    if ! command -v python3 &> /dev/null; then
        missing_deps+=("python3")
    fi

    # Check for esptool
    if ! command -v esptool.py &> /dev/null; then
        missing_deps+=("esptool")
    fi

    if [ ${#missing_deps[@]} -ne 0 ]; then
        print_error "Missing dependencies: ${missing_deps[*]}"
        print_info "Please install the missing dependencies and try again."
        print_info "To install PlatformIO: pip install platformio"
        exit 1
    fi

    print_success "All dependencies found"
}

check_device() {
    print_step "Checking M5Stack device connection..."

    # Check for common USB device paths
    local device_paths=(
        "/dev/ttyUSB0"
        "/dev/ttyUSB1"
        "/dev/ttyACM0"
        "/dev/ttyACM1"
    )

    local device_found=false

    for device in "${device_paths[@]}"; do
        if [ -e "$device" ]; then
            print_info "Found device at: $device"
            device_found=true
            export UPLOAD_PORT="$device"
            break
        fi
    done

    if [ "$device_found" = false ]; then
        print_warning "No M5Stack device found"
        print_info "Please connect your M5Stack Core2 and try again"
        return 1
    fi

    return 0
}

cleanup_build() {
    if [ "$CLEAN_BUILD" = true ]; then
        print_step "Cleaning previous build artifacts..."

        # Clean PlatformIO build cache
        pio run -t clean --project-dir "$PROJECT_ROOT" --environment "$ENVIRONMENT" || {
            print_error "Failed to clean build artifacts"
            return 1
        }

        # Remove custom build directories
        rm -rf "$BUILD_DIR" "$DIST_DIR" 2>/dev/null || true

        print_success "Build artifacts cleaned"
    fi
}

calculate_build_size() {
    if [ -d "$FIRMWARE_DIR/$ENVIRONMENT" ]; then
        local firmware_file="$FIRMWARE_DIR/$ENVIRONMENT/firmware.bin"
        if [ -f "$firmware_file" ]; then
            CURRENT_BUILD_SIZE=$(stat -c%s "$firmware_file" 2>/dev/null || stat -f%z "$firmware_file" 2>/dev/null || echo 0)
            return 0
        fi
    fi
    return 1
}

display_build_stats() {
    print_step "Build Statistics:"

    if [ "$BUILD_DURATION" -gt 0 ]; then
        local minutes=$((BUILD_DURATION / 60))
        local seconds=$((BUILD_DURATION % 60))
        print_info "Build time: ${minutes}m ${seconds}s"
    fi

    if [ "$CURRENT_BUILD_SIZE" -gt 0 ]; then
        local size_kb=$((CURRENT_BUILD_SIZE / 1024))
        print_info "Firmware size: ${size_kb} KB"

        if [ "$PREV_BUILD_SIZE" -gt 0 ]; then
            local size_diff=$((CURRENT_BUILD_SIZE - PREV_BUILD_SIZE))
            local size_diff_kb=$((size_diff / 1024))
            if [ "$size_diff" -gt 0 ]; then
                print_warning "Size increase: +${size_diff_kb} KB"
            elif [ "$size_diff" -lt 0 ]; then
                print_success "Size decrease: ${size_diff_kb#-} KB"
            else
                print_info "Size unchanged"
            fi
        fi

        # Flash usage percentage (assuming 16MB flash)
        local flash_percent=$((CURRENT_BUILD_SIZE * 100 / 16777216))
        if [ "$flash_percent" -gt 80 ]; then
            print_warning "Flash usage: ${flash_percent}% (Getting high!)"
        else
            print_info "Flash usage: ${flash_percent}%"
        fi
    fi
}

# ╔═══════════════════════════════════════════════════════════════════════════╗
# ║                    BUILD FUNCTIONS                                       ║
# ╚═══════════════════════════════════════════════════════════════════════════╝

run_tests() {
    if [ "$TEST" = true ]; then
        print_step "Running unit tests..."

        pio test --project-dir "$PROJECT_ROOT" --environment "$ENVIRONMENT" || {
            print_error "Tests failed"
            return 1
        }

        print_success "All tests passed"
    fi
}

build_firmware() {
    print_header "Building $PROJECT_NAME"
    print_info "Environment: $ENVIRONMENT"
    print_info "Platform: $PLATFORM"
    print_info "Build date: $BUILD_DATE"

    BUILD_START_TIME=$(date +%s)

    # Check for previous build size
    calculate_build_size && PREV_BUILD_SIZE=$CURRENT_BUILD_SIZE

    # Build the firmware
    local build_cmd="pio run --project-dir \"$PROJECT_ROOT\" --environment \"$ENVIRONMENT\""
    if [ "$VERBOSE" = true ]; then
        build_cmd="$build_cmd --verbose"
    fi

    print_step "Compiling firmware..."
    eval $build_cmd || {
        print_error "Build failed"
        return 1
    }

    BUILD_END_TIME=$(date +%s)
    BUILD_DURATION=$((BUILD_END_TIME - BUILD_START_TIME))

    # Calculate new build size
    calculate_build_size

    print_success "Firmware built successfully"
    display_build_stats

    return 0
}

upload_firmware() {
    if [ "$UPLOAD" = true ]; then
        print_step "Preparing to upload firmware..."

        # Check device connection
        check_device || {
            if [ "$MONITOR" = true ]; then
                print_warning "Continuing without upload due to device not found"
                return 0
            else
                exit 1
            fi
        }

        print_step "Uploading firmware to device..."

        local upload_cmd="pio run --project-dir \"$PROJECT_ROOT\" --environment \"$ENVIRONMENT\" --target upload"
        if [ "$UPLOAD_PORT" ]; then
            upload_cmd="$upload_cmd --upload-port \"$UPLOAD_PORT\""
        fi

        eval $upload_cmd || {
            print_error "Upload failed"
            return 1
        }

        print_success "Firmware uploaded successfully"
    fi
}

start_monitor() {
    if [ "$MONITOR" = true ]; then
        print_step "Starting serial monitor..."
        print_info "Press Ctrl+C to exit monitor"

        local monitor_cmd="pio device monitor --project-dir \"$PROJECT_ROOT\""
        if [ "$UPLOAD_PORT" ]; then
            monitor_cmd="$monitor_cmd --port \"$UPLOAD_PORT\""
        fi

        eval $monitor_cmd
    fi
}

run_profiling() {
    if [ "$PROFILE" = true ]; then
        print_step "Building with profiling enabled..."

        # Build with profiling environment
        local profile_env="${ENVIRONMENT}-profile"
        pio run --project-dir "$PROJECT_ROOT" --environment "$profile_env" || {
            print_error "Profiling build failed"
            return 1
        }

        print_success "Profiling build complete"
        print_info "Run the firmware and check logs for profiling data"
    fi
}

package_release() {
    if [ "$PACKAGE" = true ]; then
        print_step "Creating release package..."

        # Create distribution directory
        mkdir -p "$DIST_DIR"

        # Copy firmware
        if [ -f "$FIRMWARE_DIR/$ENVIRONMENT/firmware.bin" ]; then
            cp "$FIRMWARE_DIR/$ENVIRONMENT/firmware.bin" "$DIST_DIR/"
            print_success "Firmware copied to distribution directory"
        fi

        # Copy partition table
        if [ -f "$FIRMWARE_DIR/$ENVIRONMENT/partitions.bin" ]; then
            cp "$FIRMWARE_DIR/$ENVIRONMENT/partitions.bin" "$DIST_DIR/"
        fi

        # Copy bootloader
        if [ -f "$FIRMWARE_DIR/$ENVIRONMENT/bootloader.bin" ]; then
            cp "$FIRMWARE_DIR/$ENVIRONMENT/bootloader.bin" "$DIST_DIR/"
        fi

        # Create release info
        cat > "$DIST_DIR/release_info.txt" << EOF
Hive Multi-Game Platform v2.0.0
================================
Build Date: $BUILD_DATE
Environment: $ENVIRONMENT
Platform: $PLATFORM
Firmware Size: $((CURRENT_BUILD_SIZE / 1024)) KB

Installation:
1. Connect M5Stack Core2 to your computer
2. Use esptool.py to flash the firmware:
   esptool.py --port <PORT> write_flash --flash_mode dio \
     --flash_freq 80m --flash_size 16MB 0x0 bootloader.bin \
     0x8000 partitions.bin 0x10000 firmware.bin

3. Reset the device to launch the multi-game platform

For more information, see the documentation in the docs/ directory.
EOF

        # Create zip archive
        local archive_name="hive-platform-v2.0.0-$(date +%Y%m%d-%H%M%S).zip"
        cd "$PROJECT_ROOT"
        zip -r "$archive_name" dist/ -x "*.git*" "*.DS_Store*" "*/tmp/*"

        print_success "Release package created: $archive_name"
        print_info "Package contents available in: $DIST_DIR"
    fi
}

# ╔═══════════════════════════════════════════════════════════════════════════╗
# ║                    HELP AND USAGE                                        ║
# ╚═══════════════════════════════════════════════════════════════════════════╝

show_help() {
    cat << EOF
${CYAN}Hive Multi-Game Platform Build Script v$SCRIPT_VERSION${NC}

${YELLOW}USAGE:${NC}
    $0 [OPTIONS]

${YELLOW}OPTIONS:${NC}
    -e, --environment ENV    Build environment (default: m5stack-core2-hive)
    -c, --clean              Clean build artifacts before building
    -u, --upload             Upload firmware to device after building
    -m, --monitor            Start serial monitor after uploading
    -v, --verbose            Verbose build output
    -p, --profile            Build with profiling enabled
    -t, --test               Run unit tests
    -r, --package            Create release package
    -h, --help               Show this help message

${YELLOW}EXAMPLES:${NC}
    $0                       Build firmware
    $0 -c -u -m              Clean build, upload, and start monitor
    $0 -e m5stack-core2-dev  Build development version
    $0 -t -p                 Run tests and build with profiling
    $0 -c -u -m -r           Clean, upload, monitor, and package

${YELLOW}ENVIRONMENTS:${NC}
    m5stack-core2-hive       Production build
    m5stack-core2-dev        Development build
    m5stack-core2-test       Testing build
    m5stack-core2-profile    Profiling build

${YELLOW}EXIT CODES:${NC}
    0    Success
    1    General error
    2    Build failed
    3    Upload failed
    4    Tests failed

EOF
}

# ╔═══════════════════════════════════════════════════════════════════════════╗
# ║                    MAIN EXECUTION                                        ║
# ╚═══════════════════════════════════════════════════════════════════════════╝

main() {
    # Parse command line arguments
    while [[ $# -gt 0 ]]; do
        case $1 in
            -e|--environment)
                ENVIRONMENT="$2"
                shift 2
                ;;
            -c|--clean)
                CLEAN_BUILD=true
                shift
                ;;
            -u|--upload)
                UPLOAD=true
                shift
                ;;
            -m|--monitor)
                MONITOR=true
                shift
                ;;
            -v|--verbose)
                VERBOSE=true
                shift
                ;;
            -p|--profile)
                PROFILE=true
                shift
                ;;
            -t|--test)
                TEST=true
                shift
                ;;
            -r|--package)
                PACKAGE=true
                shift
                ;;
            -h|--help)
                HELP=true
                shift
                ;;
            *)
                print_error "Unknown option: $1"
                show_help
                exit 1
                ;;
        esac
    done

    # Show help if requested
    if [ "$HELP" = true ]; then
        show_help
        exit 0
    fi

    # Print script banner
    echo -e "${CYAN}"
    echo "╔═══════════════════════════════════════════════════════════════════════════╗"
    echo "║           HIVE MULTI-GAME PLATFORM BUILD SCRIPT v$SCRIPT_VERSION              ║"
    echo "║                    Automated M5Stack Build System                        ║"
    echo "╚═══════════════════════════════════════════════════════════════════════════╝"
    echo -e "${NC}"

    # Change to project directory
    cd "$PROJECT_ROOT" || {
        print_error "Failed to change to project directory: $PROJECT_ROOT"
        exit 1
    }

    # Execute build pipeline
    check_dependencies || exit 1

    if [ "$TEST" = true ]; then
        run_tests || exit 4
    fi

    cleanup_build
    build_firmware || exit 2

    if [ "$PROFILE" = true ]; then
        run_profiling || exit 2
    fi

    upload_firmware || exit 3
    start_monitor

    if [ "$PACKAGE" = true ]; then
        package_release || exit 2
    fi

    print_success "Build process completed successfully!"
}

# Trap for cleanup on exit
trap cleanup_build EXIT

# Handle interrupt signals
trap 'print_warning "Build interrupted by user"; exit 1' INT TERM

# Execute main function
main "$@"