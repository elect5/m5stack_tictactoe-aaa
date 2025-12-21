/*
 * ╔═══════════════════════════════════════════════════════════════════════════╗
 * ║                  ADVANCED PHYSICS ENGINE IMPLEMENTATION                       ║
 * ║               High-Performance Collision Detection & Response                   ║
 * ╚═══════════════════════════════════════════════════════════════════════════╝
 */

#include "AdvancedPhysicsEngine.h"
#include <algorithm>
#include <cmath>
#include <unordered_set>
#include <cassert>

namespace HiveGames {

// ============================================================================
// SPATIAL HASH IMPLEMENTATION
// ============================================================================

SpatialHash::SpatialHash(float cellSize, int tableSize)
    : cellSize(cellSize), tableSize(tableSize) {
    cellMap.reserve(tableSize * 2);
}

void SpatialHash::clear() {
    cellMap.clear();
}

void SpatialHash::insertBody(PhysicsBody* body) {
    if (!body || !body->shape) return;

    // Get AABB of the body
    Vector2D min, max;
    body->shape->getAABB(min, max);

    // Convert to world space
    min = min + body->position;
    max = max + body->position;

    // Calculate cell bounds
    int minCellX = static_cast<int>(std::floor(min.x / cellSize));
    int minCellY = static_cast<int>(std::floor(min.y / cellSize));
    int maxCellX = static_cast<int>(std::floor(max.x / cellSize));
    int maxCellY = static_cast<int>(std::floor(max.y / cellSize));

    // Insert into all overlapping cells
    for (int x = minCellX; x <= maxCellX; x++) {
        for (int y = minCellY; y <= maxCellY; y++) {
            int hash = hashCoords(x, y);
            cellMap.emplace(hash, body);
        }
    }
}

void SpatialHash::insert(const std::vector<PhysicsBody*>& bodies) {
    clear();
    for (PhysicsBody* body : bodies) {
        if (body && body->isAwake) {
            insertBody(body);
        }
    }
}

void SpatialHash::query(PhysicsBody* body, std::vector<PhysicsBody*>& results) {
    if (!body || !body->shape) return;

    results.clear();

    // Get expanded AABB for query (with speculative distance)
    Vector2D min, max;
    body->shape->getAABB(min, max);

    float expansion = body->speculativeRadius + 5.0f; // Extra margin
    min = body->position + min - Vector2D(expansion, expansion);
    max = body->position + max + Vector2D(expansion, expansion);

    queryRegion(min.x, min.y, max.x, max.y, results);

    // Remove self from results
    results.erase(std::remove(results.begin(), results.end(), body), results.end());
}

void SpatialHash::queryRegion(float minX, float minY, float maxX, float maxY,
                            std::vector<PhysicsBody*>& results) {
    std::unordered_set<PhysicsBody*> uniqueBodies;

    // Calculate cell bounds
    int minCellX = static_cast<int>(std::floor(minX / cellSize));
    int minCellY = static_cast<int>(std::floor(minY / cellSize));
    int maxCellX = static_cast<int>(std::floor(maxX / cellSize));
    int maxCellY = static_cast<int>(std::floor(maxY / cellSize));

    // Query all overlapping cells
    for (int x = minCellX; x <= maxCellX; x++) {
        for (int y = minCellY; y <= maxCellY; y++) {
            int hash = hashCoords(x, y);
            auto range = cellMap.equal_range(hash);
            for (auto it = range.first; it != range.second; ++it) {
                uniqueBodies.insert(it->second);
            }
        }
    }

    // Convert set to vector
    results.clear();
    results.reserve(uniqueBodies.size());
    for (PhysicsBody* body : uniqueBodies) {
        if (body && body->isAwake) {
            results.push_back(body);
        }
    }
}

// ============================================================================
// PHYSICS BODY IMPLEMENTATION
// ============================================================================

void PhysicsBody::integrateVelocity(float dt) {
    if (isStatic || !isAwake) return;

    // Verlet integration for velocity
    velocity = velocity + acceleration * dt;

    // Apply damping
    velocity = velocity * pow(damping, dt);

    // Clamp maximum velocity
    float speed = velocity.magnitude();
    if (speed > 300.0f) { // maxLinearVelocity from config
        velocity = velocity.normalized() * 300.0f;
    }

    oldVelocity = velocity;
}

void PhysicsBody::integratePosition(float dt) {
    if (isStatic || !isAwake) return;

    oldPosition = position;
    position = position + velocity * dt;

    // Update angle for rotating bodies
    angle += angularVelocity * dt;

    // Keep angle in range [0, 2π]
    while (angle < 0) angle += 2 * M_PI;
    while (angle > 2 * M_PI) angle -= 2 * M_PI;
}

void PhysicsBody::applyImpulse(const Vector2D& impulse) {
    if (isStatic || !isAwake) return;

    velocity = velocity + impulse * inverseMass;
    wakeUp();
}

void PhysicsBody::applyForce(const Vector2D& newForce) {
    if (isStatic) return;

    force = force + newForce;
    wakeUp();
}

void PhysicsBody::setMass(float mass) {
    this->mass = mass;
    inverseMass = mass > 0.0f ? 1.0f / mass : 0.0f;
}

void PhysicsBody::setStatic(bool isStatic) {
    this->isStatic = isStatic;
    if (isStatic) {
        velocity = Vector2D(0, 0);
        acceleration = Vector2D(0, 0);
        canSleep = true;
        putToSleep();
    }
}

bool PhysicsBody::shouldSleep() const {
    if (!canSleep || isStatic) return false;

    // Check if body is nearly stationary
    float speedThreshold = 0.5f; // velocityThreshold
    float positionThreshold = 0.1f; // positionThreshold

    bool velocityLow = velocity.magnitude() < speedThreshold;
    bool positionStable = (position - oldPosition).magnitude() < positionThreshold;

    return velocityLow && positionStable;
}

void PhysicsBody::wakeUp() {
    if (!isAwake) {
        isAwake = true;
        sleepTimer = 0.0f;
    }
}

void PhysicsBody::putToSleep() {
    isAwake = false;
    velocity = Vector2D(0, 0);
    acceleration = Vector2D(0, 0);
    force = Vector2D(0, 0);
    angularVelocity = 0.0f;
}

// ============================================================================
// COLLISION DETECTOR IMPLEMENTATION
// ============================================================================

bool CollisionDetector::detectCollision(PhysicsBody* bodyA, PhysicsBody* bodyB,
                                       CollisionManifold& manifold) {
    if (!bodyA || !bodyB || !bodyA->shape || !bodyB->shape) {
        return false;
    }

    manifold.bodyA = bodyA;
    manifold.bodyB = bodyB;

    // Check collision categories and masks
    if ((bodyA->collisionCategory & bodyB->collisionMask) == 0 ||
        (bodyB->collisionCategory & bodyA->collisionMask) == 0) {
        return false;
    }

    // Dispatch to appropriate collision function
    bool collision = false;

    if (bodyA->shape->type == ShapeType::CIRCLE && bodyB->shape->type == ShapeType::CIRCLE) {
        collision = detectCircleCircle(bodyA, bodyB, manifold);
    } else if (bodyA->shape->type == ShapeType::CIRCLE && bodyB->shape->type == ShapeType::AABB) {
        collision = detectCircleAABB(bodyA, bodyB, manifold);
    } else if (bodyA->shape->type == ShapeType::AABB && bodyB->shape->type == ShapeType::CIRCLE) {
        collision = detectCircleAABB(bodyB, bodyA, manifold);
    } else if (bodyA->shape->type == ShapeType::AABB && bodyB->shape->type == ShapeType::AABB) {
        collision = detectAABBAABB(bodyA, bodyB, manifold);
    }

    if (collision) {
        // Calculate combined material properties
        manifold.restitution = sqrt(bodyA->restitution * bodyB->restitution);
        manifold.friction = sqrt(bodyA->friction * bodyB->friction);
        manifold.massSum = bodyA->mass + bodyB->mass;

        // Calculate contact normal tangent
        if (manifold.normal.magnitude() > 0.001f) {
            Vector2D tangentVec = manifold.normal.perpendicular();
            manifold.tangent = tangentVec.normalized();
        }

        // Cache contact normals for sleeping bodies
        bodyA->contactNormals[bodyB] = manifold.normal;
        bodyB->contactNormals[bodyA] = manifold.normal * -1;
    }

    return collision;
}

bool CollisionDetector::detectCircleCircle(PhysicsBody* bodyA, PhysicsBody* bodyB,
                                         CollisionManifold& manifold) {
    CircleShape* circleA = static_cast<CircleShape*>(bodyA->shape);
    CircleShape* circleB = static_cast<CircleShape*>(bodyB->shape);

    Vector2D diff = bodyB->position - bodyA->position;
    float distance = diff.magnitude();
    float radiusSum = circleA->radius + circleB->radius;

    if (distance >= radiusSum) {
        return false; // No collision
    }

    // Collision detected
    manifold.pointCount = 1;

    if (distance > 0.001f) {
        // Circles are separated, calculate normal
        manifold.normal = diff.normalized();
        manifold.points[0] = bodyA->position + manifold.normal * circleA->radius;
        manifold.depths[0] = radiusSum - distance;
    } else {
        // Circles are on top of each other
        manifold.normal = Vector2D(1, 0); // Arbitrary normal
        manifold.points[0] = bodyA->position;
        manifold.depths[0] = radiusSum;
    }

    return true;
}

bool CollisionDetector::detectCircleAABB(PhysicsBody* circleBody, PhysicsBody* aabbBody,
                                       CollisionManifold& manifold) {
    CircleShape* circle = static_cast<CircleShape*>(circleBody->shape);
    AABBShape* aabb = static_cast<AABBShape*>(aabbBody->shape);

    // Find closest point on AABB to circle center
    Vector2D circlePos = circleBody->position;
    Vector2D aabbMin = aabbBody->position - aabb->extents;
    Vector2D aabbMax = aabbBody->position + aabb->extents;

    Vector2D closestPoint;
    closestPoint.x = constrain(circlePos.x, aabbMin.x, aabbMax.x);
    closestPoint.y = constrain(circlePos.y, aabbMin.y, aabbMax.y);

    // Check if circle contains the closest point
    Vector2D diff = circlePos - closestPoint;
    float distance = diff.magnitude();

    if (distance >= circle->radius) {
        return false; // No collision
    }

    // Collision detected
    manifold.pointCount = 1;

    if (distance > 0.001f) {
        // Normal points from AABB to circle
        manifold.normal = diff.normalized();
        manifold.points[0] = closestPoint;
        manifold.depths[0] = circle->radius - distance;
    } else {
        // Circle center is inside AABB
        // Find shortest distance to AABB edge
        float dxLeft = circlePos.x - aabbMin.x;
        float dxRight = aabbMax.x - circlePos.x;
        float dyTop = circlePos.y - aabbMin.y;
        float dyBottom = aabbMax.y - circlePos.y;

        float minDist = std::min({dxLeft, dxRight, dyTop, dyBottom});

        if (minDist == dxLeft) {
            manifold.normal = Vector2D(-1, 0);
        } else if (minDist == dxRight) {
            manifold.normal = Vector2D(1, 0);
        } else if (minDist == dyTop) {
            manifold.normal = Vector2D(0, -1);
        } else {
            manifold.normal = Vector2D(0, 1);
        }

        manifold.points[0] = circlePos;
        manifold.depths[0] = circle->radius;
    }

    return true;
}

bool CollisionDetector::detectAABBAABB(PhysicsBody* bodyA, PhysicsBody* bodyB,
                                       CollisionManifold& manifold) {
    AABBShape* aabbA = static_cast<AABBShape*>(bodyA->shape);
    AABBShape* aabbB = static_cast<AABBShape*>(bodyB->shape);

    Vector2D minA = bodyA->position - aabbA->extents;
    Vector2D maxA = bodyA->position + aabbA->extents;
    Vector2D minB = bodyB->position - aabbB->extents;
    Vector2D maxB = bodyB->position + aabbB->extents;

    // Check if AABBs overlap
    if (maxA.x < minB.x || maxB.x < minA.x || maxA.y < minB.y || maxB.y < minA.y) {
        return false; // No collision
    }

    // Calculate overlap on each axis
    float overlapX = std::min(maxA.x, maxB.x) - std::max(minA.x, minB.x);
    float overlapY = std::min(maxA.y, maxB.y) - std::max(minA.y, minB.y);

    manifold.pointCount = 1;

    // Use smallest overlap as penetration depth and normal
    if (overlapX < overlapY) {
        manifold.depths[0] = overlapX;
        if (bodyA->position.x < bodyB->position.x) {
            manifold.normal = Vector2D(1, 0);
            manifold.points[0] = Vector2D(maxA.x, bodyA->position.y);
        } else {
            manifold.normal = Vector2D(-1, 0);
            manifold.points[0] = Vector2D(minA.x, bodyA->position.y);
        }
    } else {
        manifold.depths[0] = overlapY;
        if (bodyA->position.y < bodyB->position.y) {
            manifold.normal = Vector2D(0, 1);
            manifold.points[0] = Vector2D(bodyA->position.x, maxA.y);
        } else {
            manifold.normal = Vector2D(0, -1);
            manifold.points[0] = Vector2D(bodyA->position.x, minA.y);
        }
    }

    return true;
}

bool CollisionDetector::detectSpeculativeCollision(PhysicsBody* bodyA, PhysicsBody* bodyB,
                                                CollisionManifold& manifold) {
    // Expand shapes by speculative distance
    float speculativeDist = bodyA->speculativeRadius + bodyB->speculativeRadius;

    // Temporarily expand collision shapes
    if (bodyA->shape->type == ShapeType::CIRCLE) {
        CircleShape* circle = static_cast<CircleShape*>(bodyA->shape);
        float originalRadius = circle->radius;
        circle->radius += speculativeDist;

        bool collision = detectCollision(bodyA, bodyB, manifold);

        circle->radius = originalRadius;
        return collision;
    } else if (bodyB->shape->type == ShapeType::CIRCLE) {
        CircleShape* circle = static_cast<CircleShape*>(bodyB->shape);
        float originalRadius = circle->radius;
        circle->radius += speculativeDist;

        bool collision = detectCollision(bodyA, bodyB, manifold);

        circle->radius = originalRadius;
        return collision;
    }

    return detectCollision(bodyA, bodyB, manifold);
}

bool CollisionDetector::detectContinuousCollision(PhysicsBody* bodyA, PhysicsBody* bodyB,
                                                float maxTime, float& timeOfImpact) {
    timeOfImpact = maxTime;

    if (bodyA->shape->type == ShapeType::CIRCLE && bodyB->shape->type == ShapeType::CIRCLE) {
        return sweepCircleCircle(bodyA, bodyB, timeOfImpact);
    } else if (bodyA->shape->type == ShapeType::CIRCLE && bodyB->shape->type == ShapeType::AABB) {
        return sweepCircleAABB(bodyA, bodyB, timeOfImpact);
    } else if (bodyA->shape->type == ShapeType::AABB && bodyB->shape->type == ShapeType::CIRCLE) {
        return sweepCircleAABB(bodyB, bodyA, timeOfImpact);
    }

    return false;
}

bool CollisionDetector::sweepCircleCircle(PhysicsBody* bodyA, PhysicsBody* bodyB, float& timeOfImpact) {
    CircleShape* circleA = static_cast<CircleShape*>(bodyA->shape);
    CircleShape* circleB = static_cast<CircleShape*>(bodyB->shape);

    Vector2D startPosA = bodyA->position - bodyA->velocity * timeOfImpact;
    Vector2D startPosB = bodyB->position - bodyB->velocity * timeOfImpact;
    Vector2D relPos = startPosB - startPosA;
    Vector2D relVel = bodyB->velocity - bodyA->velocity;
    float radiusSum = circleA->radius + circleB->radius;

    // Solve quadratic equation for time of impact
    float a = relVel.dot(relVel);
    float b = 2.0f * relPos.dot(relVel);
    float c = relPos.dot(relPos) - radiusSum * radiusSum;

    float discriminant = b * b - 4.0f * a * c;
    if (discriminant < 0 || a == 0) {
        return false; // No collision
    }

    float sqrtDiscriminant = sqrt(discriminant);
    float t1 = (-b - sqrtDiscriminant) / (2.0f * a);
    float t2 = (-b + sqrtDiscriminant) / (2.0f * a);

    // Use the earliest positive time
    if (t1 >= 0 && t1 <= timeOfImpact) {
        timeOfImpact = t1;
        return true;
    } else if (t2 >= 0 && t2 <= timeOfImpact) {
        timeOfImpact = t2;
        return true;
    }

    return false;
}

bool CollisionDetector::sweepCircleAABB(PhysicsBody* circleBody, PhysicsBody* aabbBody, float& timeOfImpact) {
    // Simplified sweep for Circle-AABB - use multiple samples
    const int samples = 8;
    float sampleInterval = timeOfImpact / samples;

    for (int i = 0; i <= samples; i++) {
        float t = i * sampleInterval;

        Vector2D circlePos = circleBody->position - circleBody->velocity * (timeOfImpact - t);
        Vector2D aabbPos = aabbBody->position - aabbBody->velocity * (timeOfImpact - t);

        // Temporarily update positions for collision test
        Vector2D originalCirclePos = circleBody->position;
        Vector2D originalAABBPos = aabbBody->position;

        circleBody->position = circlePos;
        aabbBody->position = aabbPos;

        CollisionManifold manifold;
        bool collision = detectCircleAABB(circleBody, aabbBody, manifold);

        // Restore original positions
        circleBody->position = originalCirclePos;
        aabbBody->position = originalAABBPos;

        if (collision) {
            timeOfImpact = t;
            return true;
        }
    }

    return false;
}

// ============================================================================
// CONSTRAINT SOLVER IMPLEMENTATION
// ============================================================================

void ConstraintSolver::solveConstraints(std::vector<CollisionManifold>& manifolds, float dt) {
    // Clear previous constraints
    clearConstraints();

    // Generate constraints from manifolds
    for (auto& manifold : manifolds) {
        solveContactConstraint(manifold, dt);
        solveFrictionConstraint(manifold);
        applyPositionCorrection(manifold, dt);
    }
}

void ConstraintSolver::solveContactConstraint(CollisionManifold& manifold, float dt) {
    PhysicsBody* bodyA = manifold.bodyA;
    PhysicsBody* bodyB = manifold.bodyB;

    float bias = 0.2f; // Position correction bias (baumgarte)

    for (int i = 0; i < manifold.pointCount; i++) {
        Vector2D rA = manifold.points[i] - bodyA->position;
        Vector2D rB = manifold.points[i] - bodyB->position;

        // Calculate relative velocity at contact point
        Vector2D relativeVelocity = bodyB->velocity - bodyA->velocity;
        float velocityAlongNormal = relativeVelocity.dot(manifold.normal);

        // Don't resolve if velocities are separating
        if (velocityAlongNormal > 0) {
            continue;
        }

        // Calculate restitution
        float e = manifold.restitution;
        float j = -(1.0f + e) * velocityAlongNormal;

        // Apply impulse
        float impulseMagnitude = j / manifold.massSum;
        Vector2D impulse = manifold.normal * impulseMagnitude;

        bodyA->velocity = bodyA->velocity - impulse * bodyA->inverseMass;
        bodyB->velocity = bodyB->velocity + impulse * bodyB->inverseMass;

        // Accumulate impulse for warm starting
        manifold.normalImpulse += impulseMagnitude;
    }
}

void ConstraintSolver::solveFrictionConstraint(CollisionManifold& manifold) {
    PhysicsBody* bodyA = manifold.bodyB;
    PhysicsBody* bodyB = manifold.bodyB;

    for (int i = 0; i < manifold.pointCount; i++) {
        Vector2D rA = manifold.points[i] - bodyA->position;
        Vector2D rB = manifold.points[i] - bodyB->position;

        // Calculate relative velocity at contact point
        Vector2D relativeVelocity = bodyB->velocity - bodyA->velocity;
        Vector2D tangentVelocity = relativeVelocity - manifold.normal * relativeVelocity.dot(manifold.normal);

        // Calculate friction impulse
        float frictionCoefficient = manifold.friction;
        float maxFriction = frictionCoefficient * manifold.normalImpulse;

        Vector2D frictionImpulse = tangentVelocity * (-1.0f);
        float frictionMagnitude = frictionImpulse.magnitude();

        if (frictionMagnitude > maxFriction) {
            frictionImpulse = frictionImpulse.normalized() * maxFriction;
        }

        bodyA->velocity = bodyA->velocity + frictionImpulse * bodyA->inverseMass;
        bodyB->velocity = bodyB->velocity - frictionImpulse * bodyB->inverseMass;

        manifold.tangentImpulse += frictionMagnitude;
    }
}

void ConstraintSolver::applyPositionCorrection(CollisionManifold& manifold, float bias) {
    const float slop = 0.01f; // Penetration slop
    const float percent = 0.8f; // Correction percentage

    Vector2D correction = manifold.normal * (std::max(manifold.depths[0] - slop, 0.0f) / manifold.massSum * percent);

    manifold.bodyA->position = manifold.bodyA->position - correction * manifold.bodyA->inverseMass;
    manifold.bodyB->position = manifold.bodyB->position + correction * manifold.bodyB->inverseMass;
}

void ConstraintSolver::clearConstraints() {
    constraints.clear();
}

// ============================================================================
// ADVANCED PHYSICS ENGINE IMPLEMENTATION
// ============================================================================

AdvancedPhysicsEngine::AdvancedPhysicsEngine(const PhysicsConfig& config)
    : config(config), accumulator(0.0f), frameCount(0), averageFrameTime(0.0f),
      collisionTests(0), actualCollisions(0), nextBodyId(1) {

    spatialHash = std::make_unique<SpatialHash>(32.0f, 1024);
    collisionDetector = std::make_unique<CollisionDetector>();
    constraintSolver = std::make_unique<ConstraintSolver>();

    bodies.reserve(128);
    manifolds.reserve(64);
    bodyPool.reserve(64);
}

AdvancedPhysicsEngine::~AdvancedPhysicsEngine() {
    clearBodies();
}

void AdvancedPhysicsEngine::step(float dt) {
    frameCount++;
    averageFrameTime = averageFrameTime * 0.99f + dt * 0.01f;

    // Fixed timestep with accumulator
    accumulator += dt;
    const float fixedTimeStep = config.timeStep;

    while (accumulator >= fixedTimeStep) {
        // Physics sub-step
        integrateForces(fixedTimeStep);

        // Continuous collision detection for high-velocity objects
        if (config.enableCCD) {
            continuousCollisionDetection();
        }

        // Broad-phase collision detection
        broadPhaseCollisionDetection();

        // Narrow-phase collision detection
        narrowPhaseCollisionDetection();

        // Resolve collisions
        resolveCollisions(fixedTimeStep);

        // Integrate velocities
        integrateVelocities(fixedTimeStep);

        // Update sleep states
        if (config.enableSleeping) {
            updateSleepStates(fixedTimeStep);
        }

        // Clear forces for next frame
        clearForces();

        accumulator -= fixedTimeStep;
    }

    // Cull sleeping bodies from broad-phase
    if (config.enableSleeping) {
        cullSleepingBodies();
    }
}

void AdvancedPhysicsEngine::integrateForces(float dt) {
    for (PhysicsBody* body : bodies) {
        if (!body->isAwake || body->isStatic) continue;

        // F = ma -> a = F/m
        body->acceleration = body->force * body->inverseMass;

        // Add gravity (can be made configurable)
        if (!body->isStatic && body->mass > 0) {
            body->acceleration.y += 500.0f; // Standard gravity
        }

        body->integrateVelocity(dt);
    }
}

void AdvancedPhysicsEngine::integrateVelocities(float dt) {
    for (PhysicsBody* body : bodies) {
        if (!body->isAwake || body->isStatic) continue;

        body->integratePosition(dt);
    }
}

void AdvancedPhysicsEngine::broadPhaseCollisionDetection() {
    broadPhasePairs.clear();
    collisionTests = 0;

    // Build spatial hash
    std::vector<PhysicsBody*> awakeBodies;
    for (PhysicsBody* body : bodies) {
        if (body->isAwake) {
            awakeBodies.push_back(body);
        }
    }
    spatialHash->insert(awakeBodies);

    // Find potential collision pairs
    for (PhysicsBody* bodyA : awakeBodies) {
        if (bodyA->isStatic) continue;

        std::vector<PhysicsBody*> potentialCollisions;
        spatialHash->query(bodyA, potentialCollisions);

        for (PhysicsBody* bodyB : potentialCollisions) {
            if (bodyA >= bodyB) continue; // Avoid duplicate pairs

            // Check collision categories
            if ((bodyA->collisionCategory & bodyB->collisionMask) == 0 ||
                (bodyB->collisionCategory & bodyA->collisionMask) == 0) {
                continue;
            }

            CollisionPair pair(bodyA, bodyB);
            broadPhasePairs.insert(pair);
            collisionTests++;
        }
    }
}

void AdvancedPhysicsEngine::narrowPhaseCollisionDetection() {
    manifolds.clear();
    actualCollisions = 0;

    for (const CollisionPair& pair : broadPhasePairs) {
        CollisionManifold manifold;

        bool collision = false;
        if (config.enablePositionCorrection) {
            collision = collisionDetector->detectSpeculativeCollision(pair.bodyA, pair.bodyB, manifold);
        } else {
            collision = collisionDetector->detectCollision(pair.bodyA, pair.bodyB, manifold);
        }

        if (collision) {
            manifolds.push_back(manifold);
            actualCollisions++;

            // Update collision counts for debugging
            pair.bodyA->collisionCount++;
            pair.bodyB->collisionCount++;

            // Wake up bodies on collision
            pair.bodyA->wakeUp();
            pair.bodyB->wakeUp();
        }
    }
}

void AdvancedPhysicsEngine::continuousCollisionDetection() {
    // Find bodies that need CCD (high velocity)
    float maxVelocity = 100.0f; // Threshold for CCD
    float timeStep = config.timeStep;

    for (PhysicsBody* body : bodies) {
        if (body->isStatic || !body->isAwake) continue;

        float velocity = body->velocity.magnitude();
        if (velocity > maxVelocity) {
            body->speculativeRadius = velocity * timeStep;
        } else {
            body->speculativeRadius = 0.0f;
        }
    }
}

void AdvancedPhysicsEngine::resolveCollisions(float dt) {
    // Warm starting - reuse previous impulse values
    if (config.enableWarmStarting) {
        constraintSolver->warmStartContacts();
    }

    // Solve constraints
    constraintSolver->solveConstraints(manifolds, dt);

    // Apply speculative contacts for better stability
    if (config.enablePositionCorrection) {
        constraintSolver->applySpeculativeContacts();
    }
}

void AdvancedPhysicsEngine::updateSleepStates(float dt) {
    for (PhysicsBody* body : bodies) {
        if (body->isStatic || !body->canSleep) continue;

        if (body->shouldSleep()) {
            body->sleepTimer += dt;
            if (body->sleepTimer > 0.5f) { // Sleep after 0.5 seconds of inactivity
                body->putToSleep();
            }
        } else {
            body->sleepTimer = 0.0f;
        }
    }
}

void AdvancedPhysicsEngine::cullSleepingBodies() {
    // Remove sleeping bodies from spatial hash by rebuilding it
    // This is called after position integration
}

void AdvancedPhysicsEngine::clearForces() {
    for (PhysicsBody* body : bodies) {
        body->force = Vector2D(0, 0);
    }
}

void AdvancedPhysicsEngine::addBody(PhysicsBody* body) {
    if (body) {
        body->bodyId = nextBodyId++;
        bodies.push_back(body);
    }
}

void AdvancedPhysicsEngine::removeBody(PhysicsBody* body) {
    if (!body) return;

    auto it = std::find(bodies.begin(), bodies.end(), body);
    if (it != bodies.end()) {
        bodies.erase(it);
        bodyPool.push_back(body); // Recycle body
    }
}

void AdvancedPhysicsEngine::clearBodies() {
    for (PhysicsBody* body : bodies) {
        delete body;
    }
    for (PhysicsBody* body : bodyPool) {
        delete body;
    }

    bodies.clear();
    bodyPool.clear();
    manifolds.clear();
    broadPhasePairs.clear();
    nextBodyId = 1;
}

PhysicsBody* AdvancedPhysicsEngine::createBody(const Vector2D& position, float mass) {
    PhysicsBody* body;

    if (bodyPool.empty()) {
        body = new PhysicsBody();
    } else {
        body = bodyPool.back();
        bodyPool.pop_back();
    }

    body->position = position;
    body->oldPosition = position;
    body->setMass(mass);
    body->shape = new CircleShape(8.0f); // Default circle shape
    body->shapeType = ShapeType::CIRCLE;

    return body;
}

void AdvancedPhysicsEngine::destroyBody(PhysicsBody* body) {
    removeBody(body);
}

AdvancedPhysicsEngine::PerformanceStats AdvancedPhysicsEngine::getPerformanceStats() const {
    PerformanceStats stats;
    stats.frameTime = averageFrameTime;
    stats.bodyCount = bodies.size();
    stats.collisionTests = collisionTests;
    stats.actualCollisions = actualCollisions;

    int awakeCount = 0, sleepingCount = 0;
    for (const PhysicsBody* body : bodies) {
        if (body->isAwake) {
            awakeCount++;
        } else {
            sleepingCount++;
        }
    }

    stats.awakeBodies = awakeCount;
    stats.sleepingBodies = sleepingCount;
    stats.spatialHashLoadFactor = static_cast<float>(bodies.size()) / 1024.0f;

    return stats;
}

void AdvancedPhysicsEngine::resetPerformanceCounters() {
    frameCount = 0;
    averageFrameTime = 0.0f;
    collisionTests = 0;
    actualCollisions = 0;
}

void AdvancedPhysicsEngine::debugDraw() const {
    // Implementation would depend on graphics system
    // This could draw collision shapes, contact points, AABBs, etc.
}

void AdvancedPhysicsEngine::validateSimulation() const {
    // Check for NaN values, infinite velocities, etc.
    for (const PhysicsBody* body : bodies) {
        assert(isfinite(body->position.x) && isfinite(body->position.y));
        assert(isfinite(body->velocity.x) && isfinite(body->velocity.y));
        assert(isfinite(body->mass) && body->mass >= 0.0f);
    }
}

bool AdvancedPhysicsEngine::raycast(const Vector2D& start, const Vector2D& end,
                                   Vector2D& hitPoint, Vector2D& hitNormal) const {
    // Simple raycast implementation
    float closestTime = 1.0f;
    bool hitFound = false;

    for (const PhysicsBody* body : bodies) {
        if (!body->shape || !body->isAwake) continue;

        // Simplified ray-circle intersection
        if (body->shape->type == ShapeType::CIRCLE) {
            CircleShape* circle = static_cast<CircleShape*>(body->shape);

            Vector2D d = end - start;
            Vector2D f = start - body->position;

            float a = d.dot(d);
            float b = 2.0f * f.dot(d);
            float c = f.dot(f) - circle->radius * circle->radius;

            float discriminant = b * b - 4.0f * a * c;
            if (discriminant < 0) continue;

            discriminant = sqrt(discriminant);
            float t1 = (-b - discriminant) / (2.0f * a);
            float t2 = (-b + discriminant) / (2.0f * a);

            float t = (t1 >= 0 && t1 <= 1.0f) ? t1 : t2;
            if (t >= 0 && t <= 1.0f && t < closestTime) {
                closestTime = t;
                hitPoint = start + d * t;
                hitNormal = (hitPoint - body->position).normalized();
                hitFound = true;
            }
        }
    }

    return hitFound;
}

void AdvancedPhysicsEngine::queryAABB(const Vector2D& min, const Vector2D& max,
                                     std::vector<PhysicsBody*>& results) const {
    spatialHash->queryRegion(min.x, min.y, max.x, max.y, results);
}

} // namespace HiveGames