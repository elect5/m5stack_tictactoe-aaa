/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                    HIVE GAMES - MENU SYSTEM UNIT TESTS                    ║
 * ║                   Testing Menu Navigation and Layout                     ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#pragma once
#include "../TestFramework.h"
#include "../../src/menu/MenuManager.h"
#include "../../src/menu/GameMenuSystem.h"
#include "../../src/engine/GameEngine.h"

// =============================================================================
// MENU MANAGER TESTS
// =============================================================================

UNIT_TEST(MenuManagerInitialization, "Test menu manager initializes correctly") {
    try {
        // Create mock game engine
        GameEngine engine;
        EngineConfig config = GameEngine::getDefaultConfig();

        // Create menu manager
        MenuManager menuManager(&engine);

        // Test menu manager creation
        TEST_ASSERT_NOT_NULL(&menuManager, "Menu manager should be created successfully");

        // Test initial state
        TEST_ASSERT_TRUE(menuManager.isInitialized(), "Menu manager should be initialized");
        TEST_ASSERT_TRUE(menuManager.isInMenu(), "Should start in menu mode");
        TEST_ASSERT_FALSE(menuManager.isInGame(), "Should not be in game mode initially");
        TEST_ASSERT_FALSE(menuManager.isMenuVisible(), "Menu overlay should not be visible initially");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

UNIT_TEST(MenuManagerGameRegistration, "Test game registration functionality") {
    try {
        GameEngine engine;
        MenuManager menuManager(&engine);

        // Test registering a game
        GameInfo gameInfo = {
            "testgame", "Test Game", "A test game for validation", "1.0",
            0x07FF, 0xF81F, 2, true, "Test", 2, true, 4.5f
        };

        bool registered = menuManager.registerGame(gameInfo);
        TEST_ASSERT_TRUE(registered, "Game should be registered successfully");

        // Test getting registered games
        auto games = menuManager.getRegisteredGames();
        TEST_ASSERT_TRUE(games.size() > 0, "Should have at least one registered game");

        // Test finding specific game
        auto* foundGame = menuManager.findGame("testgame");
        TEST_ASSERT_NOT_NULL(foundGame, "Should find registered game");
        TEST_ASSERT_EQUAL("testgame", foundGame->id, "Game ID should match");
        TEST_ASSERT_EQUAL("Test Game", foundGame->name, "Game name should match");
        TEST_ASSERT_EQUAL("A test game for validation", foundGame->description, "Description should match");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

UNIT_TEST(MenuManagerNavigation, "Test menu navigation functionality") {
    try {
        GameEngine engine;
        MenuManager menuManager(&engine);

        // Register test games
        menuManager.registerGame({"game1", "Game 1", "First game", "1.0", 0x07FF, 0xF81F, 1, true, "Test", 1, true, 4.0f});
        menuManager.registerGame({"game2", "Game 2", "Second game", "1.0", 0xF800, 0xFFE0, 1, true, "Test", 2, true, 4.5f});
        menuManager.registerGame({"game3", "Game 3", "Third game", "1.0", 0x07E0, 0x03E0, 1, true, "Test", 3, true, 3.5f});

        // Test navigation
        auto* currentSelection = menuManager.getCurrentSelection();
        TEST_ASSERT_NOT_NULL(currentSelection, "Should have current selection");

        // Test moving to next item
        menuManager.selectNext();
        auto* nextSelection = menuManager.getCurrentSelection();
        TEST_ASSERT_NOT_NULL(nextSelection, "Should have next selection");
        // Note: Actual selection would depend on menu layout

        // Test moving to previous item
        menuManager.selectPrevious();
        auto* prevSelection = menuManager.getCurrentSelection();
        TEST_ASSERT_NOT_NULL(prevSelection, "Should have previous selection");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

UNIT_TEST(MenuManagerGameLaunch, "Test game launching functionality") {
    try {
        GameEngine engine;
        MenuManager menuManager(&engine);

        bool gameLaunched = false;
        std::string launchedGameId;

        // Set up game launcher callback
        menuManager.setGameLauncherCallback([&](const std::string& gameId) {
            gameLaunched = true;
            launchedGameId = gameId;
        });

        // Register and launch a game
        menuManager.registerGame({"testgame", "Test Game", "Test", "1.0", 0x07FF, 0xF81F, 1, true, "Test", 1, true, 4.0f});

        // Navigate to game and select it
        menuManager.selectGame("testgame");
        menuManager.launchSelectedGame();

        TEST_ASSERT_TRUE(gameLaunched, "Game should be launched");
        TEST_ASSERT_EQUAL("testgame", launchedGameId, "Launched game ID should match");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

UNIT_TEST(MenuManagerMenuToggle, "Test menu overlay toggle functionality") {
    try {
        GameEngine engine;
        MenuManager menuManager(&engine);

        // Test initial state
        TEST_ASSERT_TRUE(menuManager.isInMenu(), "Should be in menu initially");
        TEST_ASSERT_FALSE(menuManager.isMenuVisible(), "Menu overlay should not be visible initially");

        // Test showing menu overlay
        menuManager.setMenuVisible(true);
        TEST_ASSERT_TRUE(menuManager.isMenuVisible(), "Menu overlay should be visible");

        // Test hiding menu overlay
        menuManager.setMenuVisible(false);
        TEST_ASSERT_FALSE(menuManager.isMenuVisible(), "Menu overlay should be hidden");

        // Test returning to menu
        menuManager.returnToMenu(true);
        TEST_ASSERT_TRUE(menuManager.isInMenu(), "Should be in menu after return");
        TEST_ASSERT_FALSE(menuManager.isInGame(), "Should not be in game after return");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

// =============================================================================
// GAME MENU SYSTEM TESTS
// =============================================================================

UNIT_TEST(GameMenuSystemInitialization, "Test game menu system initialization") {
    try {
        GameEngine engine;
        GameMenuSystem menuSystem(&engine);

        // Test menu system creation
        TEST_ASSERT_NOT_NULL(&menuSystem, "Game menu system should be created successfully");

        // Test initial state
        TEST_ASSERT_TRUE(menuSystem.isInitialized(), "Menu system should be initialized");
        TEST_ASSERT_EQUAL(0, menuSystem.getMenuItemCount(), "Should start with 0 menu items");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

UNIT_TEST(GameMenuSystemMenuItemManagement, "Test menu item management") {
    try {
        GameEngine engine;
        GameMenuSystem menuSystem(&engine);

        // Test adding menu items
        MenuItem item1;
        item1.id = "item1";
        item1.text = "First Item";
        item1.action = [](){ /* Action */ };

        bool added1 = menuSystem.addMenuItem(item1);
        TEST_ASSERT_TRUE(added1, "First item should be added successfully");
        TEST_ASSERT_EQUAL(1, menuSystem.getMenuItemCount(), "Should have 1 menu item");

        MenuItem item2;
        item2.id = "item2";
        item2.text = "Second Item";
        item2.action = [](){ /* Action */ };

        bool added2 = menuSystem.addMenuItem(item2);
        TEST_ASSERT_TRUE(added2, "Second item should be added successfully");
        TEST_ASSERT_EQUAL(2, menuSystem.getMenuItemCount(), "Should have 2 menu items");

        // Test finding menu items
        auto* found1 = menuSystem.findMenuItem("item1");
        TEST_ASSERT_NOT_NULL(found1, "Should find first menu item");
        TEST_ASSERT_EQUAL("item1", found1->id, "Item ID should match");
        TEST_ASSERT_EQUAL("First Item", found1->text, "Item text should match");

        auto* found2 = menuSystem.findMenuItem("item2");
        TEST_ASSERT_NOT_NULL(found2, "Should find second menu item");
        TEST_ASSERT_EQUAL("item2", found2->id, "Item ID should match");
        TEST_ASSERT_EQUAL("Second Item", found2->text, "Item text should match");

        // Test removing menu items
        bool removed1 = menuSystem.removeMenuItem("item1");
        TEST_ASSERT_TRUE(removed1, "First item should be removed successfully");
        TEST_ASSERT_EQUAL(1, menuSystem.getMenuItemCount(), "Should have 1 menu item after removal");

        auto* notFound = menuSystem.findMenuItem("item1");
        TEST_ASSERT_NULL(notFound, "Should not find removed menu item");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

UNIT_TEST(GameMenuSystemNavigation, "Test menu item navigation") {
    try {
        GameEngine engine;
        GameMenuSystem menuSystem(&engine);

        // Add multiple menu items
        for (int i = 0; i < 5; i++) {
            MenuItem item;
            item.id = "item" + std::to_string(i);
            item.text = "Item " + std::to_string(i);
            item.action = [](){ /* Action */ };
            menuSystem.addMenuItem(item);
        }

        // Test initial selection
        auto* current = menuSystem.getCurrentMenuItem();
        TEST_ASSERT_NOT_NULL(current, "Should have current menu item");
        TEST_ASSERT_EQUAL("item0", current->id, "First item should be selected initially");

        // Test next navigation
        menuSystem.selectNextItem();
        current = menuSystem.getCurrentMenuItem();
        TEST_ASSERT_NOT_NULL(current, "Should have current menu item after next");
        TEST_ASSERT_EQUAL("item1", current->id, "Second item should be selected after next");

        // Test previous navigation
        menuSystem.selectPreviousItem();
        current = menuSystem.getCurrentMenuItem();
        TEST_ASSERT_NOT_NULL(current, "Should have current menu item after previous");
        TEST_ASSERT_EQUAL("item0", current->id, "First item should be selected after previous");

        // Test wrap-around navigation
        menuSystem.selectPreviousItem(); // Should wrap to last item
        current = menuSystem.getCurrentMenuItem();
        TEST_ASSERT_NOT_NULL(current, "Should have current menu item after wrap");
        TEST_ASSERT_EQUAL("item4", current->id, "Last item should be selected after wrap");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

UNIT_TEST(GameMenuSystemActionExecution, "Test menu item action execution") {
    try {
        GameEngine engine;
        GameMenuSystem menuSystem(&engine);

        bool actionExecuted = false;
        std::string executedItemId;

        // Add menu item with test action
        MenuItem item;
        item.id = "testitem";
        item.text = "Test Item";
        item.action = [&]() {
            actionExecuted = true;
            executedItemId = "testitem";
        };

        menuSystem.addMenuItem(item);

        // Test executing current menu item
        bool executed = menuSystem.executeCurrentMenuItem();
        TEST_ASSERT_TRUE(executed, "Menu item execution should succeed");
        TEST_ASSERT_TRUE(actionExecuted, "Action should be executed");
        TEST_ASSERT_EQUAL("testitem", executedItemId, "Correct action should be executed");

        // Reset flags
        actionExecuted = false;
        executedItemId.clear();

        // Test executing specific menu item
        executed = menuSystem.executeMenuItem("testitem");
        TEST_ASSERT_TRUE(executed, "Specific menu item execution should succeed");
        TEST_ASSERT_TRUE(actionExecuted, "Action should be executed");
        TEST_ASSERT_EQUAL("testitem", executedItemId, "Correct action should be executed");

        // Test executing non-existent menu item
        executed = menuSystem.executeMenuItem("nonexistent");
        TEST_ASSERT_FALSE(executed, "Non-existent menu item execution should fail");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

UNIT_TEST(GameMenuSystemSubMenuSupport, "Test sub-menu functionality") {
    try {
        GameEngine engine;
        GameMenuSystem menuSystem(&engine);

        // Create main menu items
        MenuItem settingsItem;
        settingsItem.id = "settings";
        settingsItem.text = "Settings";
        settingsItem.isSubMenu = true;

        MenuItem audioItem;
        audioItem.id = "audio";
        audioItem.text = "Audio";
        audioItem.action = [](){ /* Audio settings */ };

        MenuItem displayItem;
        displayItem.id = "display";
        displayItem.text = "Display";
        displayItem.action = [](){ /* Display settings */ };

        // Add main settings item
        menuSystem.addMenuItem(settingsItem);

        // Test creating sub-menu
        auto subMenu = menuSystem.createSubMenu("settings");
        TEST_ASSERT_NOT_NULL(subMenu, "Sub-menu should be created successfully");

        // Add items to sub-menu
        subMenu->addMenuItem(audioItem);
        subMenu->addMenuItem(displayItem);

        TEST_ASSERT_EQUAL(1, menuSystem.getMenuItemCount(), "Main menu should have 1 item");
        TEST_ASSERT_EQUAL(2, subMenu->getMenuItemCount(), "Sub-menu should have 2 items");

        // Test sub-menu navigation
        bool enteredSubMenu = menuSystem.enterSubMenu("settings");
        TEST_ASSERT_TRUE(enteredSubMenu, "Should enter sub-menu successfully");

        auto* currentSubItem = menuSystem.getCurrentMenuItem();
        TEST_ASSERT_NOT_NULL(currentSubItem, "Should have current sub-menu item");
        TEST_ASSERT_EQUAL("audio", currentSubItem->id, "First sub-menu item should be selected");

        // Test exiting sub-menu
        bool exitedSubMenu = menuSystem.exitSubMenu();
        TEST_ASSERT_TRUE(exitedSubMenu, "Should exit sub-menu successfully");

        auto* currentMainItem = menuSystem.getCurrentMenuItem();
        TEST_ASSERT_NOT_NULL(currentMainItem, "Should have current main menu item");
        TEST_ASSERT_EQUAL("settings", currentMainItem->id, "Settings item should be selected");

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

UNIT_TEST(GameMenuSystemInputHandling, "Test menu input handling") {
    try {
        GameEngine engine;
        GameMenuSystem menuSystem(&engine);
        auto& mockM5 = TestFramework::getInstance().getMockM5();

        // Add test menu items
        for (int i = 0; i < 3; i++) {
            MenuItem item;
            item.id = "item" + std::to_string(i);
            item.text = "Item " + std::to_string(i);
            item.action = [](){ /* Action */ };
            menuSystem.addMenuItem(item);
        }

        // Test button navigation
        auto* initialSelection = menuSystem.getCurrentMenuItem();
        std::string initialId = initialSelection->id;

        // Simulate button press for next item
        mockM5.pressButtonB(); // Assume B is "next" button
        menuSystem.handleInput();

        auto* afterNext = menuSystem.getCurrentMenuItem();
        TEST_ASSERT_NOT_EQUAL(initialId, afterNext->id, "Selection should change after button press");

        // Simulate button press for previous item
        mockM5.pressButtonA(); // Assume A is "previous" button
        menuSystem.handleInput();

        auto* afterPrevious = menuSystem.getCurrentMenuItem();
        TEST_ASSERT_EQUAL(initialId, afterPrevious->id, "Selection should return to initial");

        // Simulate button press for execution
        mockM5.pressButtonC(); // Assume C is "execute" button
        menuSystem.handleInput();

        // Test touch navigation
        mockM5.setTouch(160, 80); // Touch in menu area
        menuSystem.handleInput();

        mockM5.clearTouch();
        menuSystem.handleInput();

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}

UNIT_TEST(GameMenuSystemRendering, "Test menu rendering functionality") {
    try {
        GameEngine engine;
        GameMenuSystem menuSystem(&engine);
        auto& mockDisplay = TestFramework::getInstance().getMockDisplay();

        // Add menu items with different properties
        MenuItem titleItem;
        titleItem.id = "title";
        titleItem.text = "HIVE Games";
        titleItem.isTitle = true;

        MenuItem normalItem;
        normalItem.id = "game1";
        normalItem.text = "Tic-Tac-Toe";
        normalItem.primaryColor = 0x07FF;
        normalItem.secondaryColor = 0xF81F;

        MenuItem disabledItem;
        disabledItem.id = "locked";
        disabledItem.text = "Locked Game";
        disabledItem.enabled = false;

        menuSystem.addMenuItem(titleItem);
        menuSystem.addMenuItem(normalItem);
        menuSystem.addMenuItem(disabledItem);

        // Test rendering preparation
        bool renderPrepared = menuSystem.prepareRender();
        TEST_ASSERT_TRUE(renderPrepared, "Render preparation should succeed");

        // Test menu bounds calculation
        int x, y, width, height;
        menuSystem.getMenuBounds(x, y, width, height);

        TEST_ASSERT_TRUE(width > 0, "Menu width should be positive");
        TEST_ASSERT_TRUE(height > 0, "Menu height should be positive");
        TEST_ASSERT_TRUE(x >= 0, "Menu X should be non-negative");
        TEST_ASSERT_TRUE(y >= 0, "Menu Y should be non-negative");

        // Test individual item rendering
        for (int i = 0; i < menuSystem.getMenuItemCount(); i++) {
            auto* item = menuSystem.getMenuItem(i);
            if (item) {
                int itemX, itemY, itemWidth, itemHeight;
                menuSystem.getMenuItemBounds(i, itemX, itemY, itemWidth, itemHeight);

                TEST_ASSERT_TRUE(itemWidth > 0, "Item width should be positive");
                TEST_ASSERT_TRUE(itemHeight > 0, "Item height should be positive");
            }
        }

        return TestResult::PASS;

    } catch (...) {
        return TestResult::ERROR;
    }
}