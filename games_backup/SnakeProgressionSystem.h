/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║              SNAKE PROGRESSION SYSTEM & SOCIAL FEATURES                      ║
 * ║              Achievements, Leaderboards & Unlockable Content                ║
 * ╠═══════════════════════════════════════════════════════════════════════════╣
 * ║  Features:                                                                 ║
 * ║  • 100+ achievements with tiered rewards                                   ║
 * ║  • Global and friend leaderboards with rankings                           ║
 * ║  • Skill-based matchmaking and progression                                ║
 * ║  • Unlockable skins, themes, and game modes                               ║
 * ║  • Daily challenges and seasonal events                                  ║
 * ║  • Player statistics and performance analytics                           ║
 * ║  • Social features: friends, clans, tournaments                           ║
 * ║  • Replay system with sharing capabilities                               ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#ifndef SNAKE_PROGRESSION_SYSTEM_H
#define SNAKE_PROGRESSION_SYSTEM_H

#include <vector>
#include <map>
#include <string>
#include <memory>
#include <functional>

namespace HiveGames {

/**
 * @brief Player experience levels
 */
enum class PlayerLevel {
    NOVICE = 0,          // Level 1-10
    APPRENTICE = 1,      // Level 11-25
    ADEPT = 2,           // Level 26-50
    EXPERT = 3,          // Level 51-75
    MASTER = 4,          // Level 76-100
    GRANDMASTER = 5,     // Level 101-150
    LEGEND = 6           // Level 151+
};

/**
 * @brief Achievement categories
 */
enum class AchievementCategory {
    GAMEPLAY,           // Core gameplay achievements
    COLLECTION,         // Collection-based achievements
    SOCIAL,            // Social and multiplayer achievements
    CHALLENGE,         // Challenge mode achievements
    SPECIAL,           // Special event achievements
    HIDDEN,            // Secret achievements
    SKILL,             // Skill-based achievements
    EXPLORATION,       // Exploration achievements
    COMPETITIVE,       // Competitive achievements
    CREATIVE           // Creative mode achievements
};

/**
 * @brief Achievement difficulty tiers
 */
enum class AchievementTier {
    BRONZE,            // Easy achievements
    SILVER,            // Medium achievements
    GOLD,              // Hard achievements
    PLATINUM,          // Expert achievements
    DIAMOND,           // Master achievements
    RADIANT,           // Legendary achievements
    MYTHIC            // Near-impossible achievements
};

/**
 * @brief Achievement types
 */
enum class AchievementType {
    COUNT_BASED,       // Complete X times
    SCORE_BASED,       // Achieve score X
    TIME_BASED,        // Play for X time
    STREAK_BASED,      // Achieve X streak
    COLLECTION,        // Collect X items
    COMBO,             // Achieve X combo
    SPEEDRUN,          // Complete in X time
    PERFECTION,        // Perfect run
    SURVIVAL,          // Survive for X time
    SPECIAL_EVENT      // Event-specific
};

/**
 * @brief Leaderboard types
 */
enum class LeaderboardType {
    GLOBAL_HIGH_SCORE,   // Global high scores
    WEEKLY_CHALLENGE,    // Weekly challenge scores
    DAILY_RACE,          // Daily race leaderboard
    FRIENDS_SCORES,      // Friends-only scores
    CLAN_LEADERBOARD,    // Clan rankings
    REGIONAL_SCORES,     // Regional high scores
    ACHIEVEMENT_COUNT,   // Most achievements
    PLAYTIME,            // Most playtime
    PERFECT_RUNS,        // Most perfect runs
    SPEEDRUN_RECORDS,    // Best speedrun times
    SURVIVAL_TIME,       // Longest survival
    COLLECTION_PROGRESS  // Collection completion
};

/**
 * @brief Unlockable content types
 */
enum class UnlockableType {
    SKIN,               // Snake skins
    THEME,              // Visual themes
    GAME_MODE,          // New game modes
    POWER_UP,           // Special power-ups
    EFFECT,             // Visual effects
    ABILITY,            // Special abilities
    BACKGROUND,         // Menu backgrounds
    COLOR_PALETTE,      // Color schemes
    PARTICLE_STYLE,     // Particle effects
    SOUND_PACK,         // Sound effect packs
    MUSIC_TRACK,        // Background music
    ANNOUNCER,          // Voice announcer
    PROFILE_FRAME,      // Profile customization
    BADGE,             // Profile badges
    TITLE,             // Player titles
    EMOTE,             // In-game emotes
    TAUNT              // Taunts
};

/**
 * @brief Challenge types
 */
enum class ChallengeType {
    DAILY,              // Daily challenges
    WEEKLY,             // Weekly challenges
    MONTHLY,            // Monthly challenges
    SPECIAL_EVENT,      // Limited-time events
    SEASONAL,           // Seasonal challenges
    COMMUNITY,          // Community goals
    DEVELOPER,          // Developer challenges
    TUTORIAL,           // Tutorial challenges
    SKILL_TEST,         // Skill assessment
    ENDLESS,            // Endless challenges
    RANKED,             // Ranked challenges
    CASUAL,             // Casual challenges
    COMPETITIVE,        // Competitive challenges
    COOPERATIVE         // Cooperative challenges
};

/**
 * @brief Player statistics
 */
struct PlayerStats {
    // Basic stats
    int totalGamesPlayed;
    int totalScore;
    int highScore;
    float totalPlayTime;       // In hours
    int totalFoodEaten;
    int totalDeaths;

    // Skill stats
    int perfectGames;
    int maxCombo;
    int longestStreak;
    float averageScore;
    float survivalRate;

    // Collection stats
    int achievementsUnlocked;
    int skinsUnlocked;
    int themesUnlocked;
    int gameModesUnlocked;
    float collectionProgress;

    // Social stats
    int friendsCount;
    int clanMembers;
    int tournamentsWon;
    int globalRank;
    int regionalRank;
    int clanRank;

    // Challenge stats
    int dailyChallengesCompleted;
    int weeklyChallengesCompleted;
    int specialEventsCompleted;
    int challengeStreak;

    // Performance stats
    float averageFPS;
    int bestSpeedrunTime;
    int longestSurvival;
    int highestCombo;

    // Timestamps
    unsigned long firstPlayTime;
    unsigned long lastPlayTime;
    unsigned long lastAchievementTime;
    unsigned long currentSessionStart;
};

/**
 * @brief Achievement structure
 */
struct Achievement {
    std::string id;
    std::string name;
    std::string description;
    AchievementCategory category;
    AchievementTier tier;
    AchievementType type;

    // Progress tracking
    int currentValue;
    int targetValue;
    bool isCompleted;
    bool isHidden;
    unsigned long completionTime;

    // Rewards
    int experienceReward;
    std::vector<UnlockableType> unlockables;
    std::string titleReward;
    std::string badgeReward;

    // Conditions
    std::vector<std::function<bool()>> completionConditions;
    std::map<std::string, int> requirements;

    // Display
    std::string iconPath;
    uint16_t color;
    bool showProgress;
};

/**
 * @brief Leaderboard entry
 */
struct LeaderboardEntry {
    std::string playerName;
    int score;
    unsigned long timestamp;
    int rank;
    int previousRank;
    std::string country;
    int playerLevel;
    std::string clanName;
    bool isFriend;
    bool isPlayer;
    std::string title;
};

/**
 * @brief Unlockable item
 */
struct Unlockable {
    std::string id;
    std::string name;
    std::string description;
    UnlockableType type;

    // Unlock requirements
    int requiredLevel;
    std::vector<std::string> requiredAchievements;
    int costCurrency;
    std::string unlockCondition;

    // Status
    bool isUnlocked;
    bool isPurchased;
    bool isEquipped;
    unsigned long unlockTime;

    // Rarity
    enum class Rarity { COMMON, RARE, EPIC, LEGENDARY, MYTHIC } rarity;

    // Display
    std::string iconPath;
    std::string previewPath;
    uint16_t primaryColor;
    uint16_t secondaryColor;

    // Stats
    float unlockRate;
    int usageCount;
    float popularity;
};

/**
 * @brief Challenge structure
 */
struct Challenge {
    std::string id;
    std::string name;
    std::string description;
    ChallengeType type;

    // Time limits
    unsigned long startTime;
    unsigned long endTime;
    float duration;            // In days

    // Objectives
    std::map<std::string, int> objectives;
    std::map<std::string, int> progress;

    // Rewards
    int experienceReward;
    int currencyReward;
    std::vector<std::string> unlockables;

    // Difficulty
    enum class Difficulty { EASY, MEDIUM, HARD, EXPERT, MASTER } difficulty;

    // Participation
    int participantsCount;
    int completionRate;

    // Status
    bool isActive;
    bool isCompleted;
    unsigned long completionTime;
};

/**
 * @brief Player profile
 */
struct PlayerProfile {
    std::string playerId;
    std::string username;
    std::string displayName;
    PlayerLevel level;
    int experience;
    int experienceToNext;

    // Customization
    std::string equippedSkin;
    std::string equippedTheme;
    std::string equippedTitle;
    std::string equippedBadge;
    std::vector<std::string> equippedEmotes;

    // Social
    std::vector<std::string> friends;
    std::string clanId;
    std::string clanRole;
    bool isOnline;
    unsigned long lastSeen;

    // Stats
    PlayerStats statistics;

    // Settings
    bool publicProfile;
    bool showAchievements;
    bool showStats;
    bool allowFriendRequests;

    // Privacy
    std::string country;
    std::string timezone;
    int ageGroup;
};

/**
 * @brief Snake progression system
 */
class SnakeProgressionSystem {
private:
    // Player data
    PlayerProfile currentPlayer;
    std::map<std::string, PlayerProfile> allPlayers;

    // Achievement system
    std::map<std::string, Achievement> allAchievements;
    std::vector<std::string> unlockedAchievements;

    // Leaderboards
    std::map<LeaderboardType, std::vector<LeaderboardEntry>> leaderboards;

    // Unlockables
    std::map<std::string, Unlockable> allUnlockables;
    std::vector<std::string> unlockedItems;

    // Challenges
    std::map<std::string, Challenge> activeChallenges;
    std::vector<std::string> completedChallenges;

    // Progress tracking
    std::map<std::string, int> progressTrackers;
    std::vector<std::function<void()>> updateCallbacks;

    // Storage and networking
    bool useCloudSave;
    bool isOnline;
    std::string serverEndpoint;
    unsigned long lastSyncTime;

    // Events
    std::vector<std::function<void(const Achievement&)>> achievementCallbacks;
    std::vector<std::function<void()>> levelUpCallbacks;
    std::vector<std::function<void(const std::string&)>> unlockCallbacks;

public:
    /**
     * @brief Constructor
     */
    SnakeProgressionSystem();

    /**
     * @brief Initialize progression system
     */
    bool initialize(const std::string& playerId);

    /**
     * @brief Update progression system
     */
    void update();

    /**
     * @brief Load player profile
     */
    bool loadPlayerProfile(const std::string& playerId);

    /**
     * @brief Save player profile
     */
    bool savePlayerProfile();

    /**
     * @brief Update player statistics
     */
    void updatePlayerStats(const std::string& statName, int value);

    /**
     * @brief Add experience to player
     */
    void addExperience(int exp);

    /**
     * @brief Check for level up
     */
    void checkLevelUp();

    /**
     * @brief Get player level from experience
     */
    PlayerLevel getLevelFromExperience(int exp) const;

    /**
     * @brief Get experience required for level
     */
    int getExperienceForLevel(PlayerLevel level) const;

    /**
     * @brief Update achievement progress
     */
    void updateAchievementProgress(const std::string& achievementId, int progress);

    /**
     * @brief Check achievement completion
     */
    void checkAchievements();

    /**
     * @brief Unlock achievement
     */
    bool unlockAchievement(const std::string& achievementId);

    /**
     * @brief Get achievement by ID
     */
    Achievement* getAchievement(const std::string& id);

    /**
     * @brief Get achievements by category
     */
    std::vector<Achievement> getAchievementsByCategory(AchievementCategory category);

    /**
     * @brief Get unlocked achievements
     */
    std::vector<Achievement> getUnlockedAchievements();

    /**
     * @brief Update leaderboard
     */
    void updateLeaderboard(LeaderboardType type, const std::string& playerName, int score);

    /**
     * @brief Get leaderboard entries
     */
    std::vector<LeaderboardEntry> getLeaderboard(LeaderboardType type, int maxEntries = 100);

    /**
     * @brief Get player rank
     */
    int getPlayerRank(LeaderboardType type);

    /**
     * @brief Unlock item
     */
    bool unlockItem(const std::string& itemId);

    /**
     * @brief Equip item
     */
    bool equipItem(const std::string& itemId);

    /**
     * @brief Get unlocked items by type
     */
    std::vector<Unlockable> getUnlockedItemsByType(UnlockableType type);

    /**
     * @brief Get all unlockables
     */
    std::vector<Unlockable> getAllUnlockables();

    /**
     * @brief Update challenge progress
     */
    void updateChallengeProgress(const std::string& challengeId, const std::string& objective, int progress);

    /**
     * @brief Complete challenge
     */
    bool completeChallenge(const std::string& challengeId);

    /**
     * @brief Get active challenges
     */
    std::vector<Challenge> getActiveChallenges();

    /**
     * @brief Get completed challenges
     */
    std::vector<Challenge> getCompletedChallenges();

    /**
     * @brief Generate daily challenge
     */
    void generateDailyChallenge();

    /**
     * @brief Generate weekly challenge
     */
    void generateWeeklyChallenge();

    /**
     * @brief Sync with cloud
     */
    bool syncWithCloud();

    /**
     * @brief Add friend
     */
    bool addFriend(const std::string& friendId);

    /**
     * @brief Remove friend
     */
    bool removeFriend(const std::string& friendId);

    /**
     * @brief Join clan
     */
    bool joinClan(const std::string& clanId);

    /**
     * @brief Leave clan
     */
    bool leaveClan();

    /**
     * @brief Get friends list
     */
    std::vector<PlayerProfile> getFriendsList();

    /**
     * @brief Get player statistics
     */
    const PlayerStats& getPlayerStats() const;

    /**
     * @brief Get player profile
     */
    const PlayerProfile& getPlayerProfile() const;

    /**
     * @brief Register achievement callback
     */
    void registerAchievementCallback(std::function<void(const Achievement&)> callback);

    /**
     * @brief Register level up callback
     */
    void registerLevelUpCallback(std::function<void()> callback);

    /**
     * @brief Register unlock callback
     */
    void registerUnlockCallback(std::function<void(const std::string&)> callback);

    /**
     * @brief Get progression summary
     */
    std::string getProgressionSummary() const;

    /**
     * @brief Export save data
     */
    std::string exportSaveData() const;

    /**
     * @brief Import save data
     */
    bool importSaveData(const std::string& data);

    /**
     * @brief Reset progress
     */
    void resetProgress();

private:
    /**
     * @brief Initialize achievements
     */
    void initializeAchievements();

    /**
     * @brief Initialize unlockables
     */
    void initializeUnlockables();

    /**
     * @brief Initialize challenges
     */
    void initializeChallenges();

    /**
     * @brief Load save data from storage
     */
    bool loadSaveData();

    /**
     * @brief Save data to storage
     */
    bool saveSaveData();

    /**
     * @brief Generate unique achievement ID
     */
    std::string generateAchievementId(AchievementCategory category, const std::string& name);

    /**
     * @brief Calculate achievement rarity
     */
    float calculateAchievementRarity(const Achievement& achievement);

    /**
     * @brief Update achievement statistics
     */
    void updateAchievementStats(const Achievement& achievement);

    /**
     * @brief Send notification to player
     */
    void sendNotification(const std::string& message, const std::string& type = "info");

    /**
     * @brief Check for special events
     */
    void checkSpecialEvents();

    /**
     * @brief Apply seasonal bonuses
     */
    void applySeasonalBonuses();
};

} // namespace HiveGames

#endif // SNAKE_PROGRESSION_SYSTEM_H