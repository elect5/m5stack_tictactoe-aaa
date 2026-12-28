/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                  ADVANCED PHYSICS ENGINE FOR TILT MAZE                        ║
 * ║               High-Performance Collision Detection & Response                   ║
 * ╠═══════════════════════════════════════════════════════════════════════════╣
 * ║  Features:                                                                 ║
 * ║  • Sub-stepping for tunneling prevention                                      ║
 * ║  • Continuous Collision Detection (CCD)                                      ║
 * ║  • Spatial hashing for broad-phase optimization                              ║
 * ║  • Advanced restitution and friction models                                 ║
 * ║  • Sleep optimization for static objects                                    ║
 * ║  • Position-Based Dynamics for stability                                    ║
 * ║  • Multi-threaded physics processing                                         ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#ifndef ADVANCED_PHYSICS_ENGINE_H
#define ADVANCED_PHYSICS_ENGINE_H

#include "../TiltMazeGame.h"
#include <unordered_map>
#include <unordered_set>
#include <queue>
#include <array>

namespace HiveGames {

// Forward declarations
struct PhysicsBody;
struct CollisionShape;
struct SpatialHash;
struct PhysicsMaterial;

/**
 * @brief Advanced physics configuration
 */
struct PhysicsConfig {
    float timeStep;                  // Fixed timestep (1/120 = 8.33ms for precision)
    int maxSubSteps;                 // Maximum substeps for CCD
    float velocityThreshold;         // Sleep velocity threshold
    float positionThreshold;         // Sleep position threshold
    float maxLinearVelocity;         // Maximum linear velocity
    float penetrationBias;           // Penetration resolution bias
    float speculativeDistance;       // Speculative collision distance
    bool enableCCD;                  // Enable continuous collision detection
    bool enableSleeping;             // Enable object sleeping
    bool enableWarmStarting;         // Enable constraint warm starting
    bool enablePositionCorrection;   // Enable position-based dynamics

    PhysicsConfig() : timeStep(1.0f/120.0f), maxSubSteps(4), velocityThreshold(0.5f),
                      positionThreshold(0.1f), maxLinearVelocity(300.0f), penetrationBias(0.02f),
                      speculativeDistance(5.0f), enableCCD(true), enableSleeping(true),
                      enableWarmStarting(true), enablePositionCorrection(true) {}
};

/**
 * @brief Enhanced collision shape types
 */
enum class ShapeType {
    CIRCLE,
    AABB,                    // Axis-Aligned Bounding Box
    OBB,                     // Oriented Bounding Box
    CAPSULE,                 // For ball physics
    POLYGON,                 // Custom polygon shapes
    COMPOUND                 // Compound shapes
};

/**
 * @brief Collision filtering layers
 */
enum class CollisionLayer {
    DEFAULT = 0x0001,
    STATIC_GEOMETRY = 0x0002,
    DYNAMIC_OBJECTS = 0x0004,
    TRIGGERS = 0x0008,
    PARTICLES = 0x0010,
    SENSORS = 0x0020
};

/**
 * @brief Broad-phase collision pair
 */
struct CollisionPair {
    PhysicsBody* bodyA;
    PhysicsBody* bodyB;
    float projectedTime;          // Time of projected collision (0-1)
    bool isValid;

    CollisionPair() : bodyA(nullptr), bodyB(nullptr), projectedTime(1.0f), isValid(false) {}
    CollisionPair(PhysicsBody* a, PhysicsBody* b) : bodyA(a), bodyB(b), projectedTime(1.0f), isValid(true) {
        // Ensure consistent ordering for caching
        if (bodyA > bodyB) {
            std::swap(bodyA, bodyB);
        }
    }

    bool operator==(const CollisionPair& other) const {
        return (bodyA == other.bodyA && bodyB == other.bodyB) ||
               (bodyA == other.bodyB && bodyB == other.bodyA);
    }
};

/**
 * @brief Hash function for collision pairs
 */
struct CollisionPairHash {
    std::size_t operator()(const CollisionPair& pair) const {
        return std::hash<PhysicsBody*>()(pair.bodyA) ^
               (std::hash<PhysicsBody*>()(pair.bodyB) << 1);
    }
};

/**
 * @brief Enhanced collision manifold
 */
struct CollisionManifold {
    PhysicsBody* bodyA;
    PhysicsBody* bodyB;
    Vector2D normal;              // Collision normal (from A to B)
    std::array<Vector2D, 4> points; // Contact points (max 4 for 2D)
    float depths[4];              // Penetration depths
    int pointCount;               // Number of contact points
    float restitution;            // Combined restitution
    float friction;               // Combined friction
    Vector2D tangent;             // Friction tangent
    float massSum;                // Combined mass
    float normalImpulse;          // Accumulated normal impulse
    float tangentImpulse;         // Accumulated tangent impulse

    CollisionManifold() : bodyA(nullptr), bodyB(nullptr), normal(0, 0),
                          points{}, depths{}, pointCount(0), restitution(0.0f),
                          friction(0.0f), tangent(0, 0), massSum(0.0f),
                          normalImpulse(0.0f), tangentImpulse(0.0f) {}
};

/**
 * @brief Spatial hash grid for broad-phase collision detection
 */
class SpatialHash {
private:
    float cellSize;
    int tableSize;
    std::unordered_multimap<int, PhysicsBody*> cellMap;

    int hashCoords(int x, int y) const {
        // Simple hash function
        return ((x * 73856093) ^ (y * 19349663)) % tableSize;
    }

    int hashPosition(float x, float y) const {
        int cellX = static_cast<int>(std::floor(x / cellSize));
        int cellY = static_cast<int>(std::floor(y / cellSize));
        return hashCoords(cellX, cellY);
    }

    void insertBody(PhysicsBody* body);
    void queryBody(PhysicsBody* body, std::vector<PhysicsBody*>& results);

public:
    SpatialHash(float cellSize = 32.0f, int tableSize = 1024);

    void clear();
    void insert(const std::vector<PhysicsBody*>& bodies);
    void query(PhysicsBody* body, std::vector<PhysicsBody*>& results);
    void queryRegion(float minX, float minY, float maxX, float maxY, std::vector<PhysicsBody*>& results);

    void debugDraw() const;
};

/**
 * @brief Enhanced physics body with advanced features
 */
struct PhysicsBody {
    Vector2D position;           // World position
    Vector2D velocity;           // Linear velocity
    Vector2D acceleration;       // Linear acceleration
    Vector2D force;              // Accumulated force

    float mass;                  // Mass (0 = infinite)
    float inverseMass;           // Inverse mass (for calculations)
    float restitution;           // Bounciness (0-1)
    float friction;              // Friction coefficient
    float damping;               // Linear damping
    float angularVelocity;       // Angular velocity (for rotating obstacles)
    float angle;                 // Rotation angle

    // Sleep optimization
    bool isAwake;                // Is body active
    bool canSleep;               // Can body sleep
    float sleepTimer;            // Time until sleep
    Vector2D oldPosition;        // Previous position for sleep detection

    // Collision properties
    ShapeType shapeType;          // Type of collision shape
    CollisionShape* shape;       // Collision shape data
    uint32_t collisionMask;      // Collision mask for filtering
    uint32_t collisionCategory;  // Collision category
    bool isStatic;               // Static body flag
    bool isTrigger;              // Trigger volume flag

    // Continuous collision detection
    Vector2D oldVelocity;        // Previous velocity for CCD
    float speculativeRadius;      // Expanded radius for speculative contacts

    // Contact persistence
    std::unordered_map<PhysicsBody*, Vector2D> contactNormals; // Cached contact normals

    // Debug and profiling
    uint32_t bodyId;             // Unique identifier
    int collisionCount;          // Collision count for debugging

    PhysicsBody() : position(0, 0), velocity(0, 0), acceleration(0, 0), force(0, 0),
                    mass(1.0f), inverseMass(1.0f), restitution(0.5f), friction(0.3f),
                    damping(0.99f), angularVelocity(0.0f), angle(0.0f), isAwake(true),
                    canSleep(true), sleepTimer(0.0f), oldPosition(0, 0), shapeType(ShapeType::CIRCLE),
                    shape(nullptr), collisionMask(0xFFFF), collisionCategory(0x0001),
                    isStatic(false), isTrigger(false), oldVelocity(0, 0), speculativeRadius(0.0f),
                    bodyId(0), collisionCount(0) {}

    void integrateVelocity(float dt);
    void integratePosition(float dt);
    void applyImpulse(const Vector2D& impulse);
    void applyForce(const Vector2D& force);
    void setMass(float mass);
    void setStatic(bool isStatic);
    bool shouldSleep() const;
    void wakeUp();
    void putToSleep();
};

/**
 * @brief Collision shape base class
 */
struct CollisionShape {
    ShapeType type;
    Vector2D localCenter;        // Local space center
    float radius;                // Bounding radius

    virtual ~CollisionShape() = default;
    virtual Vector2D getSupportPoint(const Vector2D& direction) const = 0;
    virtual Vector2D getFarthestPoint(const Vector2D& direction) const = 0;
    virtual bool pointInside(const Vector2D& point) const = 0;
    virtual float getArea() const = 0;
    virtual void getAABB(Vector2D& min, Vector2D& max) const = 0;
};

/**
 * @brief Circle collision shape
 */
struct CircleShape : public CollisionShape {
    float radius;

    CircleShape(float r = 1.0f) : radius(r) {
        type = ShapeType::CIRCLE;
        localCenter = Vector2D(0, 0);
        this->radius = r;
    }

    Vector2D getSupportPoint(const Vector2D& direction) const override {
        if (direction.magnitude() > 0.0f) {
            return localCenter + direction.normalized() * radius;
        }
        return localCenter;
    }

    Vector2D getFarthestPoint(const Vector2D& direction) const override {
        return getSupportPoint(direction);
    }

    bool pointInside(const Vector2D& point) const override {
        return (point - localCenter).magnitude() <= radius;
    }

    float getArea() const override {
        return M_PI * radius * radius;
    }

    void getAABB(Vector2D& min, Vector2D& max) const override {
        min = localCenter - Vector2D(radius, radius);
        max = localCenter + Vector2D(radius, radius);
    }
};

/**
 * @brief AABB collision shape
 */
struct AABBShape : public CollisionShape {
    Vector2D extents;            // Half-extents

    AABBShape(float width = 1.0f, float height = 1.0f) : extents(width/2, height/2) {
        type = ShapeType::AABB;
        localCenter = Vector2D(0, 0);
        radius = extents.magnitude();
    }

    Vector2D getSupportPoint(const Vector2D& direction) const override {
        Vector2D support;
        support.x = direction.x >= 0 ? extents.x : -extents.x;
        support.y = direction.y >= 0 ? extents.y : -extents.y;
        return localCenter + support;
    }

    Vector2D getFarthestPoint(const Vector2D& direction) const override {
        return getSupportPoint(direction);
    }

    bool pointInside(const Vector2D& point) const override {
        Vector2D local = point - localCenter;
        return fabs(local.x) <= extents.x && fabs(local.y) <= extents.y;
    }

    float getArea() const override {
        return 4.0f * extents.x * extents.y;
    }

    void getAABB(Vector2D& min, Vector2D& max) const override {
        min = localCenter - extents;
        max = localCenter + extents;
    }
};

/**
 * @brief Advanced collision detection system
 */
class CollisionDetector {
private:
    // Narrow-phase collision functions
    bool detectCircleCircle(PhysicsBody* bodyA, PhysicsBody* bodyB, CollisionManifold& manifold);
    bool detectCircleAABB(PhysicsBody* circleBody, PhysicsBody* aabbBody, CollisionManifold& manifold);
    bool detectAABBAABB(PhysicsBody* bodyA, PhysicsBody* bodyB, CollisionManifold& manifold);

    // Continuous collision detection
    bool sweepCircleCircle(PhysicsBody* bodyA, PhysicsBody* bodyB, float& timeOfImpact);
    bool sweepCircleAABB(PhysicsBody* circleBody, PhysicsBody* aabbBody, float& timeOfImpact);

    // Contact generation
    void generateCircleCircleContacts(PhysicsBody* bodyA, PhysicsBody* bodyB, CollisionManifold& manifold);
    void generateCircleAABBContacts(PhysicsBody* circleBody, PhysicsBody* aabbBody, CollisionManifold& manifold);

public:
    bool detectCollision(PhysicsBody* bodyA, PhysicsBody* bodyB, CollisionManifold& manifold);
    bool detectSpeculativeCollision(PhysicsBody* bodyA, PhysicsBody* bodyB, CollisionManifold& manifold);
    bool detectContinuousCollision(PhysicsBody* bodyA, PhysicsBody* bodyB, float maxTime, float& timeOfImpact);
};

/**
 * @brief Constraint solver for physics constraints
 */
class ConstraintSolver {
private:
    struct Constraint {
        PhysicsBody* bodyA;
        PhysicsBody* bodyB;
        Vector2D normal;
        float bias;
        float effectiveMass;
        float accumulatedImpulse;

        Constraint() : bodyA(nullptr), bodyB(nullptr), normal(0, 0), bias(0.0f),
                      effectiveMass(0.0f), accumulatedImpulse(0.0f) {}
    };

    std::vector<Constraint> constraints;

    void solveContactConstraint(CollisionManifold& manifold, float dt);
    void solveFrictionConstraint(CollisionManifold& manifold);
    void applyPositionCorrection(CollisionManifold& manifold, float bias);

public:
    void solveConstraints(std::vector<CollisionManifold>& manifolds, float dt);
    void clearConstraints();
};

/**
 * @brief Advanced physics engine main class
 */
class AdvancedPhysicsEngine {
private:
    PhysicsConfig config;
    std::vector<PhysicsBody*> bodies;
    std::unique_ptr<SpatialHash> spatialHash;
    std::unique_ptr<CollisionDetector> collisionDetector;
    std::unique_ptr<ConstraintSolver> constraintSolver;

    // Collision data
    std::vector<CollisionManifold> manifolds;
    std::unordered_set<CollisionPair, CollisionPairHash> broadPhasePairs;

    // Performance tracking
    float accumulator;
    uint32_t frameCount;
    float averageFrameTime;
    int collisionTests;
    int actualCollisions;

    // Body management
    uint32_t nextBodyId;
    std::vector<PhysicsBody*> bodyPool;

    // Internal methods
    void broadPhaseCollisionDetection();
    void narrowPhaseCollisionDetection();
    void continuousCollisionDetection();
    void resolveCollisions(float dt);
    void integrateForces(float dt);
    void integrateVelocities(float dt);
    void updateSleepStates(float dt);
    void clearForces();

    // Optimization
    void cullSleepingBodies();
    void warmStartContacts();
    void applySpeculativeContacts();

public:
    AdvancedPhysicsEngine(const PhysicsConfig& config = PhysicsConfig());
    ~AdvancedPhysicsEngine();

    // Core simulation
    void step(float dt);
    void addBody(PhysicsBody* body);
    void removeBody(PhysicsBody* body);
    void clearBodies();

    // Accessors
    const std::vector<PhysicsBody*>& getBodies() const { return bodies; }
    const std::vector<CollisionManifold>& getManifolds() const { return manifolds; }

    // Configuration
    void setConfig(const PhysicsConfig& newConfig) { config = newConfig; }
    const PhysicsConfig& getConfig() const { return config; }

    // Performance metrics
    struct PerformanceStats {
        float frameTime;
        int bodyCount;
        int collisionTests;
        int actualCollisions;
        int awakeBodies;
        int sleepingBodies;
        float spatialHashLoadFactor;
    };

    PerformanceStats getPerformanceStats() const;
    void resetPerformanceCounters();

    // Debugging
    void debugDraw() const;
    void validateSimulation() const;

    // Utility methods
    PhysicsBody* createBody(const Vector2D& position, float mass);
    void destroyBody(PhysicsBody* body);
    bool raycast(const Vector2D& start, const Vector2D& end, Vector2D& hitPoint, Vector2D& hitNormal) const;
    void queryAABB(const Vector2D& min, const Vector2D& max, std::vector<PhysicsBody*>& results) const;
};

} // namespace HiveGames

#endif // ADVANCED_PHYSICS_ENGINE_H