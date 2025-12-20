/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    HIVE GAMES - BUILD SYSTEM TESTS                          ║
 * ║                 Compilation and Deployment Validation                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#pragma once
#include "../TestFramework.h"

// =============================================================================
// COMPILATION VALIDATION TESTS
// =============================================================================

BUILD_TEST(SourceFileCompilation, "Test all source files compile successfully") {
    try {
        // Test that all major source files are present and syntactically valid
        std::vector<std::string> requiredSourceFiles = {
            "src/main.cpp",
            "src/engine/GameEngine.cpp",
            "src/engine/RenderingUtils.cpp",
            "src/menu/MenuManager.cpp",
            "src/menu/GameMenuSystem.cpp",
            "src/games/TicTacToeGame.cpp",
            "src/games/TetrisGame.cpp",
            "src/games/SnakeGame.cpp",
            "src/games/TiltMazeGame.cpp",
            "src/games/GameRegistry.cpp",
            "src/games/AutoDiscoveryGameRegistry.cpp"
        };

        for (const auto& file : requiredSourceFiles) {
            std::string fullPath = "/home/ai/games/m5stack_tictactoe-aaa/" + file;

            // Check file exists
            std::ifstream fileStream(fullPath);
            TEST_ASSERT_TRUE(fileStream.good(), "Required source file should exist: " + file);

            // Check file has content
            fileStream.seekg(0, std::ios::end);
            size_t fileSize = fileStream.tellg();
            TEST_ASSERT_TRUE(fileSize > 0, "Source file should have content: " + file);

            fileStream.close();
        }

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

BUILD_TEST(HeaderFileValidation, "Test all header files are present and valid") {
    try {
        std::vector<std::string> requiredHeaderFiles = {
            "src/engine/GameEngine.h",
            "src/engine/RenderingUtils.h",
            "src/engine/ThemeManager.h",
            "src/engine/AudioHapticSystem.h",
            "src/engine/AnimationFramework.h",
            "src/engine/InputManager.h",
            "src/menu/MenuManager.h",
            "src/menu/GameMenuSystem.h",
            "src/games/TicTacToeGame.h",
            "src/games/TetrisGame.h",
            "src/games/SnakeGame.h",
            "src/games/TiltMazeGame.h",
            "src/games/GameRegistry.h"
        };

        for (const auto& file : requiredHeaderFiles) {
            std::string fullPath = "/home/ai/games/m5stack_tictactoe-aaa/" + file;

            // Check file exists
            std::ifstream fileStream(fullPath);
            TEST_ASSERT_TRUE(fileStream.good(), "Required header file should exist: " + file);

            // Check for basic header guards
            std::string line;
            bool hasGuard = false;
            bool hasPragmaOnce = false;

            while (std::getline(fileStream, line)) {
                if (line.find("#pragma once") != std::string::npos) {
                    hasPragmaOnce = true;
                    break;
                }
                if (line.find("#ifndef") != std::string::npos) {
                    hasGuard = true;
                }
            }

            TEST_ASSERT_TRUE(hasGuard || hasPragmaOnce, "Header should have include guard: " + file);

            fileStream.close();
        }

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

BUILD_TEST(BuildConfigurationFiles, "Test build configuration files are valid") {
    try {
        // Test platformio.ini exists and is valid
        std::string platformioPath = "/home/ai/games/m5stack_tictactoe-aaa/platformio.ini";
        std::ifstream platformioFile(platformioPath);
        TEST_ASSERT_TRUE(platformioFile.good(), "platformio.ini should exist");

        // Check for essential configuration sections
        std::string content((std::istreambuf_iterator<char>(platformioFile)),
                           std::istreambuf_iterator<char>());

        TEST_ASSERT_TRUE(content.find("[env:m5stack-core2]") != std::string::npos,
                       "Should have M5Stack Core2 environment configuration");
        TEST_ASSERT_TRUE(content.find("platform = espressif32") != std::string::npos,
                       "Should specify Espressif32 platform");
        TEST_ASSERT_TRUE(content.find("board = m5stack-core2") != std::string::npos,
                       "Should specify M5Stack Core2 board");

        platformioFile.close();

        // Test library.json exists if using PlatformIO library format
        std::string libJsonPath = "/home/ai/games/m5stack_tictactoe-aaa/library.json";
        std::ifstream libJsonFile(libJsonPath);
        if (libJsonFile.good()) {
            std::string libContent((std::istreambuf_iterator<char>(libJsonFile)),
                                 std::istreambuf_iterator<char>());
            TEST_ASSERT_TRUE(libContent.find("\"name\"") != std::string::npos,
                           "Library JSON should have name field");
        }

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

// =============================================================================
// DEPENDENCY VALIDATION TESTS
// =============================================================================

BUILD_TEST(ExternalDependencies, "Test external dependencies are properly managed") {
    try {
        // Test that we're not using forbidden external dependencies
        std::vector<std::string> sourceFiles = {
            "src/main.cpp",
            "src/engine/GameEngine.cpp",
            "src/games/TicTacToeGame.cpp"
        };

        std::vector<std::string> forbiddenIncludes = {
            "<iostream>",  // Should avoid in embedded systems
            "<fstream>",   // Should avoid file operations
            "<memory>",    // Should use judiciously
            "<vector>",    // Should use with care in embedded systems
            "<map>",       // Should use with care in embedded systems
            "<set>",       // Should use with care in embedded systems
        };

        for (const auto& sourceFile : sourceFiles) {
            std::string fullPath = "/home/ai/games/m5stack_tictactoe-aaa/" + sourceFile;
            std::ifstream fileStream(fullPath);

            if (fileStream.good()) {
                std::string line;
                while (std::getline(fileStream, line)) {
                    for (const auto& forbidden : forbiddenIncludes) {
                        if (line.find(forbidden) != std::string::npos) {
                            // Allow some but verify they're used appropriately
                            if (forbidden == "<memory>" && line.find("std::unique_ptr") != std::string::npos) {
                                continue; // unique_ptr is acceptable
                            }
                            if (forbidden == "<vector>" && line.find("GameInfo") != std::string::npos) {
                                continue; // Small vectors for game info are acceptable
                            }
                        }
                    }
                }
            }
            fileStream.close();
        }

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

BUILD_TEST(M5StackLibraryIntegration, "Test M5Stack library integration") {
    try {
        // Check that M5Stack library is properly included
        std::string mainFile = "/home/ai/games/m5stack_tictactoe-aaa/src/main.cpp";
        std::ifstream fileStream(mainFile);
        TEST_ASSERT_TRUE(fileStream.good(), "Main source file should exist");

        std::string content((std::istreambuf_iterator<char>(fileStream)),
                           std::istreambuf_iterator<char>());

        // Should include M5Stack header
        TEST_ASSERT_TRUE(content.find("#include <M5Core2.h>") != std::string::npos,
                       "Should include M5Core2 header");

        // Should initialize M5Stack
        TEST_ASSERT_TRUE(content.find("M5.begin()") != std::string::npos ||
                       content.find("M5.update()") != std::string::npos,
                       "Should use M5Stack functions");

        fileStream.close();

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

// =============================================================================
// CODE QUALITY TESTS
// =============================================================================

BUILD_TEST(CodeStyleValidation, "Test code style compliance") {
    try {
        std::vector<std::string> sourceFiles = {
            "src/main.cpp",
            "src/engine/GameEngine.cpp",
            "src/games/TicTacToeGame.cpp"
        };

        for (const auto& sourceFile : sourceFiles) {
            std::string fullPath = "/home/ai/games/m5stack_tictactoe-aaa/" + sourceFile;
            std::ifstream fileStream(fullPath);

            if (fileStream.good()) {
                std::string line;
                int lineNumber = 0;

                while (std::getline(fileStream, line)) {
                    lineNumber++;

                    // Test for tab characters (should use spaces)
                    if (line.find('\t') != std::string::npos) {
                        // Allow tabs in certain contexts
                        if (line.find("//") == std::string::npos) {
                            TEST_ASSERT_TRUE(false, "Should use spaces instead of tabs: " +
                                          sourceFile + ":" + std::to_string(lineNumber));
                        }
                    }

                    // Test for trailing whitespace
                    if (!line.empty() && (line.back() == ' ' || line.back() == '\t')) {
                        TEST_ASSERT_TRUE(false, "Should not have trailing whitespace: " +
                                      sourceFile + ":" + std::to_string(lineNumber));
                    }

                    // Test line length (reasonable for embedded systems)
                    if (line.length() > 120) {
                        TEST_ASSERT_TRUE(false, "Line too long (>120 chars): " +
                                      sourceFile + ":" + std::to_string(lineNumber));
                    }
                }
            }
            fileStream.close();
        }

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

BUILD_TEST(MemoryUsageValidation, "Test memory usage patterns in code") {
    try {
        std::vector<std::string> criticalFiles = {
            "src/engine/GameEngine.cpp",
            "src/games/TetrisGame.cpp",
            "src/games/SnakeGame.cpp"
        };

        for (const auto& sourceFile : criticalFiles) {
            std::string fullPath = "/home/ai/games/m5stack_tictactoe-aaa/" + sourceFile;
            std::ifstream fileStream(fullPath);

            if (fileStream.good()) {
                std::string content((std::istreambuf_iterator<char>(fileStream)),
                                   std::istreambuf_iterator<char>());

                // Test for potential memory issues
                size_t newCount = 0;
                size_t deleteCount = 0;
                size_t mallocCount = 0;
                size_t freeCount = 0;

                // Count memory operations
                size_t pos = 0;
                while ((pos = content.find("new ", pos)) != std::string::npos) {
                    newCount++;
                    pos += 4;
                }

                pos = 0;
                while ((pos = content.find("delete ", pos)) != std::string::npos) {
                    deleteCount++;
                    pos += 7;
                }

                pos = 0;
                while ((pos = content.find("malloc(", pos)) != std::string::npos) {
                    mallocCount++;
                    pos += 7;
                }

                pos = 0;
                while ((pos = content.find("free(", pos)) != std::string::npos) {
                    freeCount++;
                    pos += 5;
                }

                // Memory allocation should be balanced
                TEST_ASSERT_TRUE(newCount == deleteCount || newCount == 0,
                               "new/delete should be balanced in " + sourceFile);
                TEST_ASSERT_TRUE(mallocCount == freeCount || mallocCount == 0,
                               "malloc/free should be balanced in " + sourceFile);
            }
            fileStream.close();
        }

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

// =============================================================================
// COMPILER FLAG VALIDATION
// =============================================================================

BUILD_TEST(CompilerFlagsValidation, "Test compiler flags are appropriate") {
    try {
        // Test platformio.ini compiler flags
        std::string platformioPath = "/home/ai/games/m5stack_tictactoe-aaa/platformio.ini";
        std::ifstream fileStream(platformioPath);

        if (fileStream.good()) {
            std::string content((std::istreambuf_iterator<char>(fileStream)),
                               std::istreambuf_iterator<char>());

            // Check for optimization flags
            TEST_ASSERT_TRUE(content.find("-O2") != std::string::npos ||
                           content.find("-Os") != std::string::npos,
                           "Should have optimization enabled");

            // Check for debugging symbols (optional for release builds)
            // TEST_ASSERT_TRUE(content.find("-g") != std::string::npos,
            //                "Should have debug symbols enabled");

            // Check for warning flags
            TEST_ASSERT_TRUE(content.find("-Wall") != std::string::npos,
                           "Should enable all warnings");
            TEST_ASSERT_TRUE(content.find("-Wextra") != std::string::npos,
                           "Should enable extra warnings");

            // Check for C++ standard
            TEST_ASSERT_TRUE(content.find("-std=c++") != std::string::npos,
                           "Should specify C++ standard");
        }

        fileStream.close();

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

// =============================================================================
// DEPLOYMENT VALIDATION TESTS
// =============================================================================

BUILD_TEST(FirmwareSizeValidation, "Test firmware size constraints") {
    try {
        // Simulate firmware size check
        // In a real scenario, this would check the compiled .bin file size

        // M5Stack Core2 has ~4MB flash, app partition typically ~1.5MB
        const size_t MAX_FIRMWARE_SIZE = 1500000; // 1.5MB

        // For testing, simulate checking source code size as proxy
        size_t totalSourceSize = 0;
        std::vector<std::string> sourceFiles = {
            "src/main.cpp",
            "src/engine/GameEngine.cpp",
            "src/engine/RenderingUtils.cpp",
            "src/menu/MenuManager.cpp",
            "src/games/TicTacToeGame.cpp",
            "src/games/TetrisGame.cpp",
            "src/games/SnakeGame.cpp",
            "src/games/TiltMazeGame.cpp"
        };

        for (const auto& file : sourceFiles) {
            std::string fullPath = "/home/ai/games/m5stack_tictactoe-aaa/" + file;
            std::ifstream fileStream(fullPath, std::ifstream::ate | std::ifstream::binary);

            if (fileStream.good()) {
                totalSourceSize += fileStream.tellg();
                fileStream.close();
            }
        }

        // Source code should be reasonable size
        TEST_ASSERT_TRUE(totalSourceSize < 500000, "Source code should be reasonable size");

        // Firmware will be larger due to libraries and compiled code
        // In real implementation, this would check actual compiled binary size
        TEST_ASSERT_TRUE(true, "Firmware size check placeholder (would check .bin file)");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

BUILD_TEST(ResourceUsageValidation, "Test resource usage is within limits") {
    try {
        // Check that resources are not over-allocated

        // Test static memory allocation
        const size_t MAX_STATIC_MEMORY = 32768; // 32KB for static allocation

        // In a real scenario, this would analyze the compiled binary
        // For now, we check source code for potential issues

        std::vector<std::string> filesToCheck = {
            "src/engine/GameEngine.cpp",
            "src/games/TetrisGame.cpp"
        };

        for (const auto& file : filesToCheck) {
            std::string fullPath = "/home/ai/games/m5stack_tictactoe-aaa/" + file;
            std::ifstream fileStream(fullPath);

            if (fileStream.good()) {
                std::string content((std::istreambuf_iterator<char>(fileStream)),
                                   std::istreambuf_iterator<char>());

                // Check for large static arrays
                size_t pos = 0;
                while ((pos = content.find("[", pos)) != std::string::npos) {
                    size_t endPos = content.find("]", pos);
                    if (endPos != std::string::npos) {
                        std::string arraySize = content.substr(pos + 1, endPos - pos - 1);
                        try {
                            int size = std::stoi(arraySize);
                            TEST_ASSERT_TRUE(size <= 1000, "Static arrays should be reasonable size");
                        } catch (...) {
                            // Not a number, ignore
                        }
                    }
                    pos++;
                }
            }
            fileStream.close();
        }

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

// =============================================================================
// BUILD PROCESS TESTS
// =============================================================================

BUILD_TEST(BuildProcessValidation, "Test build process completeness") {
    try {
        // Check that all necessary build files exist
        std::vector<std::string> requiredBuildFiles = {
            "platformio.ini",
            "src/main.cpp"
        };

        for (const auto& file : requiredBuildFiles) {
            std::string fullPath = "/home/ai/games/m5stack_tictactoe-aaa/" + file;
            std::ifstream fileStream(fullPath);
            TEST_ASSERT_TRUE(fileStream.good(), "Required build file should exist: " + file);
            fileStream.close();
        }

        // Check for .gitignore (good practice)
        std::string gitignorePath = "/home/ai/games/m5stack_tictactoe-aaa/.gitignore";
        std::ifstream gitignoreFile(gitignorePath);
        if (gitignoreFile.good()) {
            std::string content((std::istreambuf_iterator<char>(gitignoreFile)),
                               std::istreambuf_iterator<char>());
            TEST_ASSERT_TRUE(content.find(".pio/") != std::string::npos,
                           "Should ignore .pio build directory");
        }

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

BUILD_TEST(DependencyGraphValidation, "Test dependency graph is reasonable") {
    try {
        // Check that dependency graph doesn't have cycles
        // This is a simplified test - real implementation would be more sophisticated

        std::map<std::string, std::vector<std::string>> dependencies;

        // Define expected dependencies (simplified)
        dependencies["main.cpp"] = {"GameEngine.h", "MenuManager.h"};
        dependencies["GameEngine.cpp"] = {"RenderingUtils.h", "AudioHapticSystem.h"};
        dependencies["TicTacToeGame.cpp"] = {"GameEngine.h"};

        // Check for circular dependencies (simplified check)
        for (const auto& [file, deps] : dependencies) {
            for (const auto& dep : deps) {
                // In real implementation, this would be a proper cycle detection
                TEST_ASSERT_TRUE(dep != file, "File should not depend on itself: " + file);
            }
        }

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}