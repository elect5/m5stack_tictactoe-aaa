#!/usr/bin/env python3
"""
╔═══════════════════════════════════════════════════════════════════════════╗
║           HIVE MULTI-GAME PLATFORM - BUILD INFO GENERATOR                ║
║              Generates build-time information and version data             ║
╚═══════════════════════════════════════════════════════════════════════════╝
"""

import os
import sys
import json
import subprocess
import datetime
import platform
import hashlib
from pathlib import Path

def get_git_info():
    """Get git repository information."""
    git_info = {
        'branch': 'unknown',
        'commit': 'unknown',
        'commit_short': 'unknown',
        'dirty': False,
        'tag': None
    }

    try:
        # Get current branch
        result = subprocess.run(['git', 'rev-parse', '--abbrev-ref', 'HEAD'],
                              capture_output=True, text=True, check=False)
        if result.returncode == 0:
            git_info['branch'] = result.stdout.strip()

        # Get current commit
        result = subprocess.run(['git', 'rev-parse', 'HEAD'],
                              capture_output=True, text=True, check=False)
        if result.returncode == 0:
            git_info['commit'] = result.stdout.strip()
            git_info['commit_short'] = git_info['commit'][:8]

        # Check if working directory is dirty
        result = subprocess.run(['git', 'status', '--porcelain'],
                              capture_output=True, text=True, check=False)
        if result.returncode == 0:
            git_info['dirty'] = len(result.stdout.strip()) > 0

        # Get current tag
        result = subprocess.run(['git', 'describe', '--tags', '--exact-match'],
                              capture_output=True, text=True, check=False)
        if result.returncode == 0:
            git_info['tag'] = result.stdout.strip()

    except (subprocess.SubprocessError, FileNotFoundError):
        pass  # Git not available

    return git_info

def get_system_info():
    """Get system information."""
    return {
        'platform': platform.system(),
        'platform_release': platform.release(),
        'platform_version': platform.version(),
        'architecture': platform.machine(),
        'hostname': platform.node(),
        'processor': platform.processor(),
        'python_version': platform.python_version()
    }

def calculate_file_hashes():
    """Calculate SHA256 hashes for important source files."""
    hashes = {}

    # Files to hash
    important_files = [
        'src/main.cpp',
        'src/engine/GameEngine.cpp',
        'src/engine/GameEngine.h',
        'include/engine/GameManager.h',
        'src/games/GameRegistry.cpp',
        'platformio.ini'
    ]

    for file_path in important_files:
        if os.path.exists(file_path):
            try:
                with open(file_path, 'rb') as f:
                    file_hash = hashlib.sha256(f.read()).hexdigest()[:16]
                    hashes[file_path] = file_hash
            except Exception as e:
                print(f"Warning: Could not hash {file_path}: {e}")

    return hashes

def get_build_config():
    """Get build configuration from environment."""
    config = {}

    # Get PlatformIO environment info
    config['pio_env'] = os.environ.get('PIOENV', 'unknown')
    config['pio_platform'] = os.environ.get('PIOPLATFORM', 'unknown')
    config['pio_framework'] = os.environ.get('PIOFRAMEWORK', 'unknown')
    config['pio_board'] = os.environ.get('PIOBOARD', 'unknown')

    # Build type
    build_type = 'release'
    if config['pio_env'] and 'dev' in config['pio_env'].lower():
        build_type = 'debug'
    elif config['pio_env'] and 'test' in config['pio_env'].lower():
        build_type = 'test'
    elif config['pio_env'] and 'profile' in config['pio_env'].lower():
        build_type = 'profile'

    config['build_type'] = build_type

    return config

def generate_build_info():
    """Generate comprehensive build information."""
    now = datetime.datetime.now()

    build_info = {
        'project': {
            'name': 'Hive Multi-Game Platform',
            'version': '2.0.0',
            'description': 'Unified M5Stack multi-game gaming system',
            'author': 'Hive Engine Studios'
        },
        'build': {
            'timestamp': now.isoformat(),
            'timestamp_unix': int(now.timestamp()),
            'date': now.strftime('%Y-%m-%d'),
            'time': now.strftime('%H:%M:%S'),
            'timezone': str(datetime.datetime.now(datetime.timezone.utc).astimezone().tzinfo)
        },
        'git': get_git_info(),
        'system': get_system_info(),
        'config': get_build_config(),
        'files': calculate_file_hashes()
    }

    # Calculate build signature
    build_signature_data = json.dumps(build_info, sort_keys=True)
    build_info['build']['signature'] = hashlib.sha256(build_signature_data.encode()).hexdigest()[:16]

    return build_info

def write_header_file(build_info):
    """Write build information to a C++ header file."""
    include_dir = Path('include')
    include_dir.mkdir(exist_ok=True)

    header_file = include_dir / 'build_info.h'

    with open(header_file, 'w') as f:
        f.write('/*\n')
        f.write(' * ╔═══════════════════════════════════════════════════════════════════════════╗\n')
        f.write(' * ║           HIVE MULTI-GAME PLATFORM - BUILD INFORMATION               ║\n')
        f.write(' * ║              Auto-generated build information header                  ║\n')
        f.write(' * ╚═══════════════════════════════════════════════════════════════════════════╝\n')
        f.write(' */\n\n')
        f.write('#ifndef BUILD_INFO_H\n')
        f.write('#define BUILD_INFO_H\n\n')
        f.write('#include <Arduino.h>\n\n')

        # Version information
        f.write('// Version Information\n')
        f.write(f'#define HIVE_VERSION "{build_info["project"]["version"]}"\n')
        f.write(f'#define HIVE_VERSION_MAJOR 2\n')
        f.write(f'#define HIVE_VERSION_MINOR 0\n')
        f.write(f'#define HIVE_VERSION_PATCH 0\n')
        f.write(f'#define HIVE_BUILD_NUMBER "{build_info["build"]["date"]}"\n\n')

        # Build information
        f.write('// Build Information\n')
        f.write(f'#define HIVE_BUILD_DATE "{build_info["build"]["date"]}"\n')
        f.write(f'#define HIVE_BUILD_TIME "{build_info["build"]["time"]}"\n')
        f.write(f'#define HIVE_BUILD_TIMESTAMP "{build_info["build"]["timestamp"]}"\n')
        f.write(f'#define HIVE_BUILD_TYPE "{build_info["config"]["build_type"]}"\n')
        f.write(f'#define HIVE_BUILD_SIGNATURE "{build_info["build"]["signature"]}"\n\n')

        # Git information
        if build_info['git']['commit'] != 'unknown':
            f.write('// Git Information\n')
            f.write(f'#define HIVE_GIT_COMMIT "{build_info["git"]["commit"]}"\n')
            f.write(f'#define HIVE_GIT_COMMIT_SHORT "{build_info["git"]["commit_short"]}"\n')
            f.write(f'#define HIVE_GIT_BRANCH "{build_info["git"]["branch"]}"\n')
            if build_info['git']['dirty']:
                f.write('#define HIVE_GIT_DIRTY 1\n')
            else:
                f.write('#define HIVE_GIT_DIRTY 0\n')
            f.write('\n')

        # PlatformIO environment
        if build_info['config']['pio_env'] != 'unknown':
            f.write('// PlatformIO Environment\n')
            f.write(f'#define HIVE_PIO_ENV "{build_info["config"]["pio_env"]}"\n')
            f.write(f'#define HIVE_PIO_PLATFORM "{build_info["config"]["pio_platform"]}"\n')
            f.write(f'#define HIVE_PIO_BOARD "{build_info["config"]["pio_board"]}"\n\n')

        # Build features
        f.write('// Build Features\n')
        if build_info['config']['build_type'] == 'debug':
            f.write('#define HIVE_DEBUG_MODE 1\n')
        else:
            f.write('#define HIVE_DEBUG_MODE 0\n')

        if 'test' in build_info['config']['pio_env']:
            f.write('#define HIVE_TEST_MODE 1\n')
        else:
            f.write('#define HIVE_TEST_MODE 0\n')

        f.write('\n// Function declarations\n')
        f.write('const char* getBuildInfo();\n')
        f.write('const char* getSystemInfo();\n')
        f.write('bool isDebugBuild();\n')
        f.write('bool isTestBuild();\n\n')

        f.write('#endif // BUILD_INFO_H\n')

def write_source_file(build_info):
    """Write build information source file."""
    src_dir = Path('src')
    build_info_file = src_dir / 'build_info.cpp'

    with open(build_info_file, 'w') as f:
        f.write('/*\n')
        f.write(' * ╔═══════════════════════════════════════════════════════════════════════════╗\n')
        f.write(' * ║           HIVE MULTI-GAME PLATFORM - BUILD INFORMATION               ║\n')
        f.write(' * ║              Auto-generated build information source                 ║\n')
        f.write(' * ╚═══════════════════════════════════════════════════════════════════════════╝\n')
        f.write(' */\n\n')
        f.write('#include "build_info.h"\n')
        f.write('#include <Arduino.h>\n\n')

        # Build info JSON string
        build_info_json = json.dumps(build_info, indent=2)
        f.write('// Build information as JSON string\n')
        f.write('const char* getBuildInfo() {\n')
        f.write('    static const char buildInfo[] = R"(\n')
        f.write(build_info_json)
        f.write('\n)";\n')
        f.write('    return buildInfo;\n')
        f.write('}\n\n')

        # System info function
        system_info = {
            'platform': build_info['system']['platform'],
            'architecture': build_info['system']['architecture'],
            'python_version': build_info['system']['python_version']
        }
        system_info_json = json.dumps(system_info, indent=2)

        f.write('// System information as JSON string\n')
        f.write('const char* getSystemInfo() {\n')
        f.write('    static const char sysInfo[] = R"(\n')
        f.write(system_info_json)
        f.write('\n)";\n')
        f.write('    return sysInfo;\n')
        f.write('}\n\n')

        # Feature check functions
        f.write('// Build feature checks\n')
        f.write('bool isDebugBuild() {\n')
        f.write('    return HIVE_DEBUG_MODE == 1;\n')
        f.write('}\n\n')

        f.write('bool isTestBuild() {\n')
        f.write('    return HIVE_TEST_MODE == 1;\n')
        f.write('}\n\n')

def write_build_json(build_info):
    """Write build information to JSON file for external tools."""
    build_dir = Path('.build_cache')
    build_dir.mkdir(exist_ok=True)

    json_file = build_dir / 'build_info.json'

    with open(json_file, 'w') as f:
        json.dump(build_info, f, indent=2)

def main():
    """Main entry point."""
    try:
        print("Generating build information...")

        # Generate build information
        build_info = generate_build_info()

        # Write files
        write_header_file(build_info)
        write_source_file(build_info)
        write_build_json(build_info)

        print(f"✅ Build information generated successfully")
        print(f"   Version: {build_info['project']['name']} v{build_info['project']['version']}")
        print(f"   Build: {build_info['build']['date']} {build_info['build']['time']}")
        print(f"   Type: {build_info['config']['build_type']}")
        if build_info['git']['commit'] != 'unknown':
            print(f"   Git: {build_info['git']['commit_short']} ({build_info['git']['branch']})")

        return 0

    except Exception as e:
        print(f"❌ Error generating build information: {e}")
        return 1

if __name__ == '__main__':
    sys.exit(main())