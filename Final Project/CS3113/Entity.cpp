#include "Entity.h"

Entity::Entity() :
    mPosition{ 0.0f, 0.0f }, mMovement{ 0.0f, 0.0f },
    mVelocity{ 0.0f, 0.0f }, mAcceleration{ 0.0f, 0.0f },
    mScale{ DEFAULT_SIZE, DEFAULT_SIZE },
    mColliderDimensions{ DEFAULT_SIZE, DEFAULT_SIZE },
    mTexture{}, mTextureType{ SINGLE }, mSpriteSheetDimensions{},
    mAnimationAtlas{}, mAnimationIndices{}, mDirection{ RIGHT },
    mFrameSpeed{ 0 }, mSpeed{ DEFAULT_SPEED }, mAngle{ 0.0f },
    mEntityType{ NONE }, mAIType{ WANDERER }, mAIState{ IDLE } {}

Entity::Entity(
    Vector2     position,
    Vector2     scale,
    const char *textureFilepath,
    EntityType  entityType
) :
    mPosition{ position }, mMovement{ 0.0f, 0.0f },
    mVelocity{ 0.0f, 0.0f }, mAcceleration{ 0.0f, 0.0f },
    mScale{ scale }, mColliderDimensions{ scale },
    mTexture{ LoadTexture(textureFilepath) }, mTextureType{ SINGLE },
    mSpriteSheetDimensions{}, mAnimationAtlas{}, mAnimationIndices{},
    mDirection{ RIGHT }, mFrameSpeed{ 0 }, mSpeed{ DEFAULT_SPEED },
    mAngle{ 0.0f }, mEntityType{ entityType }, mAIType{ WANDERER },
    mAIState{ IDLE } {}

Entity::Entity(
    Vector2                               position,
    Vector2                               scale,
    const char                           *textureFilepath,
    TextureType                           textureType,
    Vector2                               spriteSheetDimensions,
    std::map<Direction, std::vector<int>> animationAtlas,
    EntityType                            entityType
) :
    mPosition{ position }, mMovement{ 0.0f, 0.0f },
    mVelocity{ 0.0f, 0.0f }, mAcceleration{ 0.0f, 0.0f },
    mScale{ scale }, mColliderDimensions{ scale },
    mTexture{ LoadTexture(textureFilepath) }, mTextureType{ textureType },
    mSpriteSheetDimensions{ spriteSheetDimensions },
    mAnimationAtlas{ animationAtlas },
    mAnimationIndices{ animationAtlas.at(RIGHT) }, mDirection{ RIGHT },
    mFrameSpeed{ DEFAULT_FRAME_SPEED }, mSpeed{ DEFAULT_SPEED },
    mAngle{ 0.0f }, mEntityType{ entityType }, mAIType{ WANDERER },
    mAIState{ IDLE } {}

Entity::~Entity() { UnloadTexture(mTexture); }
/**
 * Iterates through a list of collidable entities, checks for collisions with
 * the player entity, and resolves any vertical overlap by adjusting the
 * player's position and velocity accordingly.
 *
 * @param collidableEntities An array of pointers to `Entity` objects that
 * represent the entities that the current `Entity` instance can potentially
 * collide with. The `collisionCheckCount` parameter specifies the number of
 * entities in the `collidableEntities` array that need to be checked for
 * collision.
 * @param collisionCheckCount The number of entities that the current entity
 * (`Entity`) should check for collisions with. This parameter specifies how
 * many entities are in the `collidableEntities` array that need to be checked
 * for collisions with the current entity.
 */
void Entity::checkCollisionY(
    Entity *collidableEntities, int collisionCheckCount
)
{
    for (int i = 0; i < collisionCheckCount; i++)
    {
        // STEP 1: For every entity that our player can collide with...
        Entity *collidableEntity = &collidableEntities[i];

        if (isColliding(collidableEntity))
        {
            // STEP 2: Calculate the distance between its centre and our centre
            //         and use that to calculate the amount of overlap between
            //         both bodies.
            float yDistance = fabs(mPosition.y - collidableEntity->mPosition.y);
            float yOverlap  = fabs(
                yDistance - (mColliderDimensions.y / 2.0f) -
                (collidableEntity->mColliderDimensions.y / 2.0f)
            );

            // STEP 3: "Unclip" ourselves from the other entity, and zero our
            //         vertical velocity.
            if (mVelocity.y > 0)
            {
                mPosition.y        -= yOverlap;
                mVelocity.y         = 0;
                mIsCollidingBottom  = true;
            }
            else if (mVelocity.y < 0)
            {
                mPosition.y     += yOverlap;
                mVelocity.y      = 0;
                mIsCollidingTop  = true;
            }
        }
    }
}

void Entity::checkCollisionX(
    Entity *collidableEntities, int collisionCheckCount
)
{
    for (int i = 0; i < collisionCheckCount; i++)
    {
        Entity *collidableEntity = &collidableEntities[i];

        if (isColliding(collidableEntity))
        {
            // When standing on a platform, we're always slightly overlapping
            // it vertically due to gravity, which causes false horizontal
            // collision detections. So the solution I found is only resolve X
            // collisions if there's significant Y overlap, preventing the
            // platform we're standing on from acting like a wall.
            float yDistance = fabs(mPosition.y - collidableEntity->mPosition.y);
            float yOverlap  = fabs(
                yDistance - (mColliderDimensions.y / 2.0f) -
                (collidableEntity->mColliderDimensions.y / 2.0f)
            );

            // Skip if barely touching vertically (standing on platform)
            if (yOverlap < Y_COLLISION_THRESHOLD) continue;

            float xDistance = fabs(mPosition.x - collidableEntity->mPosition.x);
            float xOverlap  = fabs(
                xDistance - (mColliderDimensions.x / 2.0f) -
                (collidableEntity->mColliderDimensions.x / 2.0f)
            );

            if (mVelocity.x > 0)
            {
                mPosition.x -= xOverlap;
                mVelocity.x  = 0;

                // Collision!
                mIsCollidingRight = true;
            }
            else if (mVelocity.x < 0)
            {
                mPosition.x += xOverlap;
                mVelocity.x  = 0;

                // Collision!
                mIsCollidingLeft = true;
            }
        }
    }
}

void Entity::checkCollisionY(Map *map)
{
    if (map == nullptr) return;

    Vector2 topCentreProbe = {
        mPosition.x, mPosition.y - (mColliderDimensions.y / 2.0f)
    };
    Vector2 topLeftProbe = {
        mPosition.x - (mColliderDimensions.x / 2.0f),
        mPosition.y - (mColliderDimensions.y / 2.0f)
    };
    Vector2 topRightProbe = {
        mPosition.x + (mColliderDimensions.x / 2.0f),
        mPosition.y - (mColliderDimensions.y / 2.0f)
    };

    Vector2 bottomCentreProbe = {
        mPosition.x, mPosition.y + (mColliderDimensions.y / 2.0f)
    };
    Vector2 bottomLeftProbe = {
        mPosition.x - (mColliderDimensions.x / 2.0f),
        mPosition.y + (mColliderDimensions.y / 2.0f)
    };
    Vector2 bottomRightProbe = {
        mPosition.x + (mColliderDimensions.x / 2.0f),
        mPosition.y + (mColliderDimensions.y / 2.0f)
    };

    float xOverlap = 0.0f;
    float yOverlap = 0.0f;

    // COLLISION ABOVE (jumping upward)
    if ((map->isSolidTileAt(topCentreProbe, &xOverlap, &yOverlap) ||
         map->isSolidTileAt(topLeftProbe, &xOverlap, &yOverlap) ||
         map->isSolidTileAt(topRightProbe, &xOverlap, &yOverlap)) &&
        mVelocity.y < 0.0f)
    {
        mPosition.y     += yOverlap; // push down
        mVelocity.y      = 0.0f;
        mIsCollidingTop  = true;
    }

    // COLLISION BELOW (falling downward)
    if ((map->isSolidTileAt(bottomCentreProbe, &xOverlap, &yOverlap) ||
         map->isSolidTileAt(bottomLeftProbe, &xOverlap, &yOverlap) ||
         map->isSolidTileAt(bottomRightProbe, &xOverlap, &yOverlap)) &&
        mVelocity.y > 0.0f)
    {
        mPosition.y        -= yOverlap; // push up
        mVelocity.y         = 0.0f;
        mIsCollidingBottom  = true;
    }
}

void Entity::checkCollisionX(Map *map)
{
    if (map == nullptr) return;

    Vector2 leftCentreProbe = {
        mPosition.x - (mColliderDimensions.x / 2.0f), mPosition.y
    };
    Vector2 leftTopProbe = {
        mPosition.x - (mColliderDimensions.x / 2.0f),
        mPosition.y - (mColliderDimensions.y / 2.0f)
    };
    Vector2 leftBottomProbe = {
        mPosition.x - (mColliderDimensions.x / 2.0f),
        mPosition.y + (mColliderDimensions.y / 2.0f)
    };

    Vector2 rightCentreProbe = {
        mPosition.x + (mColliderDimensions.x / 2.0f), mPosition.y
    };
    Vector2 rightTopProbe = {
        mPosition.x + (mColliderDimensions.x / 2.0f),
        mPosition.y - (mColliderDimensions.y / 2.0f)
    };
    Vector2 rightBottomProbe = {
        mPosition.x + (mColliderDimensions.x / 2.0f),
        mPosition.y + (mColliderDimensions.y / 2.0f)
    };

    float xOverlap = 0.0f;
    float yOverlap = 0.0f;

    // COLLISION ON RIGHT (moving right)
    if ((map->isSolidTileAt(rightCentreProbe, &xOverlap, &yOverlap) ||
         map->isSolidTileAt(rightTopProbe, &xOverlap, &yOverlap) ||
         map->isSolidTileAt(rightBottomProbe, &xOverlap, &yOverlap)) &&
        mVelocity.x > 0.0f && yOverlap >= 0.5f)
    {
        mPosition.x       -= xOverlap * 1.01f; // push left
        mVelocity.x        = 0.0f;
        mIsCollidingRight  = true;
    }

    // COLLISION ON LEFT (moving left)
    if ((map->isSolidTileAt(leftCentreProbe, &xOverlap, &yOverlap) ||
         map->isSolidTileAt(leftTopProbe, &xOverlap, &yOverlap) ||
         map->isSolidTileAt(leftBottomProbe, &xOverlap, &yOverlap)) &&
        mVelocity.x < 0.0f && yOverlap >= 0.5f)
    {
        mPosition.x      += xOverlap * 1.01f; // push right
        mVelocity.x       = 0.0f;
        mIsCollidingLeft  = true;
    }
}

/**
 * Checks if two entities are colliding based on their positions and collider
 * dimensions.
 *
 * @param other represents another Entity with which you want to check for
 * collision. It is a pointer to the Entity class.
 *
 * @return returns `true` if the two entities are colliding based on their
 * positions and collider dimensions, and `false` otherwise.
 */
bool Entity::isColliding(Entity *other) const
{
    if (!other->isActive() || other == this) return false;

    float xDistance = fabs(mPosition.x - other->getPosition().x) -
        ((mColliderDimensions.x + other->getColliderDimensions().x) / 2.0f);
    float yDistance = fabs(mPosition.y - other->getPosition().y) -
        ((mColliderDimensions.y + other->getColliderDimensions().y) / 2.0f);

    return xDistance < 0.0f && yDistance < 0.0f;
}

/**
 * Updates the current frame index of an entity's animation based on the
 * elapsed time and frame speed.
 *
 * @param deltaTime represents the time elapsed since the last frame update.
 */
void Entity::animate(float deltaTime)
{
    mAnimationIndices = mAnimationAtlas.at(mDirection);

    mAnimationTime += deltaTime;
    float secondsPerFrame = 1.0f / mFrameSpeed;

    if (mAnimationTime >= secondsPerFrame)
    {
        mAnimationTime = 0.0f;

        mCurrentFrameIndex++;
        mCurrentFrameIndex %= mAnimationIndices.size();
    }
}

void Entity::displayCollider()
{
    // draw the collision box
    Rectangle colliderBox = {
        mPosition.x - mColliderDimensions.x / 2.0f,
        mPosition.y - mColliderDimensions.y / 2.0f,
        mColliderDimensions.x,
        mColliderDimensions.y
    };

    DrawRectangleLines(
        colliderBox.x,      // Top-left X
        colliderBox.y,      // Top-left Y
        colliderBox.width,  // Width
        colliderBox.height, // Height
        GREEN               // Color
    );
}

void Entity::AIWander(Map *map)
{
    // turn around if we walked into a wall last frame
    if (mIsCollidingLeft)  mDirection = RIGHT;
    if (mIsCollidingRight) mDirection = LEFT;

    if (mDirection == LEFT) moveLeft();
    else moveRight();
}

void Entity::AIFollow(Entity *target)
{
    switch (mAIState)
    {
    case IDLE:
        // If the player approaches...
        if (Vector2Distance(mPosition, target->getPosition()) < 250.0f)
            // Switch to walking
            mAIState = WALKING;
        break;
    case WALKING:
        if (fabs(mPosition.x - target->getPosition().x) < FOLLOW_DEAD_ZONE)
            resetMovement();
        else if (mPosition.x > target->getPosition().x)
            moveLeft();
        else
            moveRight();
        break;
    default:
        break;
    }
}

void Entity::AILerp(Entity *target, float deltaTime)
{
    switch (mAIState)
    {
    case IDLE:
        if (Vector2Distance(mPosition, target->getPosition()) < 350.0f)
            mAIState = FOLLOWING;
        break;

    case FOLLOWING:
        // face the player
        if (target->getPosition().x < mPosition.x) mDirection = LEFT;
        else mDirection = RIGHT;

        // lerp(a, b, t) = a + (b - a) * t
        mPosition.x += (target->getPosition().x - mPosition.x)
                       * mLerpFactor * deltaTime;

        mPosition.y += (target->getPosition().y - mPosition.y)
                       * mLerpFactor * deltaTime;
        break;

    default:
        break;
    }
}

void Entity::AICrawl(Entity *target, float deltaTime)
{
    if (mAITimer > 0.0f) mAITimer -= deltaTime;

    float xDistance = target->getPosition().x - mPosition.x;
    float yDistance = target->getPosition().y - mPosition.y;

    // we line up on the player's left... or right, whichever side we're on
    float side = -1.0f;
    if (xDistance < 0.0f) side = 1.0f;

    switch (mAIState)
    {
    case FOLLOWING:
        if (xDistance < 0.0f) mDirection = LEFT;
        else mDirection = RIGHT;

        if (fabs(xDistance) < CRAWL_ATTACK_RANGE && fabs(yDistance) < CRAWL_ATTACK_HEIGHT && mAITimer <= 0.0f)
        {
            resetMovement();
            mAIState = WINDUP;
            mAITimer = CRAWL_WINDUP_TIME;
            break;
        }

        mMovement = {
            target->getPosition().x + side * CRAWL_ATTACK_RANGE * 0.6f - mPosition.x,
            target->getPosition().y - mPosition.y
        };

        if (GetLength(mMovement) < 5.0f) resetMovement();
        else Normalise(&mMovement);

        walkAroundRocks(xDistance, deltaTime);
        break;

    case WINDUP:
        resetMovement();
        if (mAITimer <= 0.0f) {
            mAIState = ATTACKING;
            mAITimer = CRAWL_ATTACK_TIME;
        }
        break;

    case ATTACKING:
        resetMovement();
        if (mAITimer <= 0.0f) {
            mAIState = RECOVERING;
            mAITimer = CRAWL_RECOVER_TIME;
        }
        break;

    case RECOVERING:

    case STUNNED:
        resetMovement();
        if (mAITimer <= 0.0f) {
            mAIState = FOLLOWING;
            mAITimer = CRAWL_REST_TIME;
        }
        break;

    case HURT:
        if (mAITimer <= 0.0f) {
            resetMovement();
            mAIState = FOLLOWING;
        }
        break;

    case DYING:
        resetMovement();
        if (mAITimer <= 0.0f) deactivate();
        break;

    case IDLE:
        resetMovement();
        if (mAITimer <= 0.0f) mAIState = FOLLOWING;
        break;

    default:
        break;
    }
}

void Entity::AIBoss(Entity *target, float deltaTime)
{
    if (mAITimer > 0.0f) mAITimer -= deltaTime;

    float xDistance = target->getPosition().x - mPosition.x;

    float side = -1.0f;
    if (xDistance < 0.0f) side = 1.0f;

    if (mAIState != STUNNED && mAIState != DYING) {
        if (xDistance < 0.0f) mDirection = LEFT;
        else mDirection = RIGHT;
    }

    switch (mAIState) {
    case FOLLOWING:
        mMovement = {
            target->getPosition().x + side * BOSS_KEEP_AWAY - mPosition.x,
            target->getPosition().y - mPosition.y
        };

        if (GetLength(mMovement) > 10.0f) Normalise(&mMovement);
        else resetMovement();
        if (mAITimer <= 0.0f ||
            (Vector2Distance(target->getPosition(), mPosition) < BOSS_SLAM_RANGE && mAITimer < BOSS_MOVE_TIME / 2.0f)) {
            resetMovement();
            mAIState = WINDUP;
            mAITimer = BOSS_WINDUP_TIME;
        }
        break;

    case WINDUP:
        resetMovement();
        if (mAITimer <= 0.0f) mAIState = ATTACKING;
        break;

    case ATTACKING:
        resetMovement();
        break;

    case RECOVERING:
    case STUNNED:
        resetMovement();
        if (mAITimer <= 0.0f) {
            mAIState = FOLLOWING;
            mAITimer = BOSS_MOVE_TIME;
        }
        break;

    case DYING:
        resetMovement();
        if (mAITimer <= 0.0f) deactivate();
        break;

    default:
        break;
    }
}

void Entity::walkAroundRocks(float xDistance, float deltaTime)
{
    if (mDetourTimer > 0.0f) mDetourTimer -= deltaTime;
    if (mIsCollidingLeft || mIsCollidingRight) mDetourTimer = CRAWL_DETOUR_TIME;

    if (mDetourTimer > 0.0f) {
        mMovement = { 0.3f, 1.0f };
        if (xDistance < 0.0f) mMovement.x = -0.3f;
        Normalise(&mMovement);
    }
}

void Entity::AICharge(Entity *target, float deltaTime)
{
    if (mAITimer > 0.0f) mAITimer -= deltaTime;

    Vector2 toTarget = Vector2Subtract(target->getPosition(), mPosition);
    float   distance = GetLength(toTarget);

    if (mAIState != ATTACKING && mAIState != STUNNED && mAIState != DYING) {
        if (toTarget.x < 0.0f) mDirection = LEFT;
        else mDirection = RIGHT;
    }

    switch (mAIState) {
    case FOLLOWING:
        resetMovement();
        if (distance > CHARGE_RANGE * 0.75f) mMovement = toTarget;
        else if (distance < CHARGE_RANGE * 0.5f) mMovement = Vector2Scale(toTarget, -1.0f);
        if (GetLength(mMovement) > 0.0f) Normalise(&mMovement);

        walkAroundRocks(toTarget.x, deltaTime);

        if (distance < CHARGE_RANGE && mAITimer <= 0.0f) {
            resetMovement();
            mAIState = WINDUP;
            mAITimer = CHARGE_WINDUP_TIME;
        }
        break;

    case WINDUP:
        resetMovement();
        if (mAITimer <= 0.0f) {
            mMovement = toTarget;
            if (distance > 0.0f) Normalise(&mMovement);
            mMovement = Vector2Scale(mMovement, CHARGE_LUNGE_POWER);

            mAIState = ATTACKING;
            mAITimer = CHARGE_ATTACK_TIME;
        }
        break;

    case ATTACKING:
        if (mAITimer <= 0.0f) {
            resetMovement();
            mAIState = RECOVERING;
            mAITimer = CHARGE_RECOVER_TIME;
        }
        break;

    case RECOVERING:
    case STUNNED:
    case IDLE:
        resetMovement();
        if (mAITimer <= 0.0f) {
            mAIState = FOLLOWING;
            mAITimer = CHARGE_COOLDOWN;
        }
        break;

    case HURT:
        if (mAITimer <= 0.0f) {
            resetMovement();
            mAIState = FOLLOWING;
        }
        break;

    case DYING:
        resetMovement();
        if (mAITimer <= 0.0f) deactivate();
        break;

    default:
        break;
    }
}

void Entity::AIZap(Entity *target, float deltaTime)
{
    if (mAITimer > 0.0f) mAITimer -= deltaTime;

    Vector2 toTarget = Vector2Subtract(target->getPosition(), mPosition);
    float   distance = GetLength(toTarget);
    if (mAIState != STUNNED && mAIState != DYING) {
        if (toTarget.x < 0.0f) mDirection = LEFT;
        else mDirection = RIGHT;
    }

    switch (mAIState) {
    case FOLLOWING:
        resetMovement();
        if (distance > ZAP_DISTANCE + 40.0f) mMovement = toTarget;
        else if (distance < ZAP_DISTANCE - 40.0f) mMovement = Vector2Scale(toTarget, -1.0f);

        if (GetLength(mMovement) > 0.0f) Normalise(&mMovement);
        walkAroundRocks(toTarget.x, deltaTime);
        if (mAITimer <= 0.0f && distance < ZAP_DISTANCE + 150.0f) {
            resetMovement();
            mAIState = WINDUP;
            mAITimer = ZAP_WINDUP_TIME;
        }
        break;

    case WINDUP:
        resetMovement();
        if (mAITimer <= 0.0f) {
            mAIState = ATTACKING;
            mAITimer = ZAP_ATTACK_TIME;
        }
        break;

    case ATTACKING:
        resetMovement();
        if (mAITimer <= 0.0f) {
            mAIState = RECOVERING;
            mAITimer = ZAP_RECOVER_TIME;
        }
        break;

    case RECOVERING:
    case STUNNED:
    case IDLE:
        resetMovement();
        if (mAITimer <= 0.0f) {
            mAIState = FOLLOWING;
            mAITimer = ZAP_COOLDOWN;
        }
        break;

    case HURT:
        if (mAITimer <= 0.0f) {
            resetMovement();
            mAIState = FOLLOWING;
        }
        break;

    case DYING:
        resetMovement();
        if (mAITimer <= 0.0f) deactivate();
        break;

    default:
        break;
    }
}

void Entity::AIActivate(Entity *target, Map *map, float deltaTime)
{
    switch (mAIType) {
    case WANDERER:
        AIWander(map);
        break;
    case FOLLOWER:
        AIFollow(target);
        break;
    case LERPER:
        AILerp(target, deltaTime);
        break;
    case CRAWLER:
        AICrawl(target, deltaTime);
        break;
    case BOSS:
        AIBoss(target, deltaTime);
        break;
    case CHARGER:
        AICharge(target, deltaTime);
        break;
    case ZAPPER:
        AIZap(target, deltaTime);
        break;
    default:
        break;
    }
}

void Entity::update(
    float   deltaTime,
    Entity *player,
    Map    *map,
    Entity *collidableEntities,
    int     collisionCheckCount
)
{
    if (mEntityStatus == INACTIVE) return;
    if (mFlashTimer > 0.0f) mFlashTimer -= deltaTime;

    if (mEntityType == NPC) AIActivate(player, map, deltaTime);
    if (mAIType == LERPER) {
        if (mTextureType == ATLAS) animate(deltaTime);
        return;
    }

    resetColliderFlags();

    mVelocity.x = mMovement.x * mSpeed;
    mVelocity.y = mMovement.y * mSpeed;

    mVelocity.x += mAcceleration.x * deltaTime;
    mVelocity.y += mAcceleration.y * deltaTime;

    mPosition.y += mVelocity.y * deltaTime;
    checkCollisionY(collidableEntities, collisionCheckCount);
    checkCollisionY(map);

    mPosition.x += mVelocity.x * deltaTime;
    checkCollisionX(collidableEntities, collisionCheckCount);
    checkCollisionX(map);

    if (mTextureType == ATLAS) animate(deltaTime);
}

void Entity::render()
{
    if (mEntityStatus == INACTIVE) return;

    if (isFlashing() && static_cast<int>(mFlashTimer / FLASH_INTERVAL) % 2 == 1) return;

    Rectangle textureArea;

    switch (mTextureType) {
    case SINGLE:
        textureArea = {
            // top-left corner
            0.0f, 0.0f,

            // bottom-right corner
            static_cast<float>(mTexture.width),
            static_cast<float>(mTexture.height)
        };
        break;
    case ATLAS:
        textureArea = getUVRectangle(
            &mTexture,
            mAnimationIndices[mCurrentFrameIndex],
            mSpriteSheetDimensions.x,
            mSpriteSheetDimensions.y
        );
        break;
    default:
        break;
    }

    // Destination rectangle 
    Rectangle destinationArea = {
        mPosition.x,
        mPosition.y,
        static_cast<float>(mScale.x),
        static_cast<float>(mScale.y)
    };

    // Origin inside the source texture 
    Vector2 originOffset = {
        static_cast<float>(mScale.x) / 2.0f,
        static_cast<float>(mScale.y) / 2.0f
    };

    // warnning flash so player can time parry
    Color tint = WHITE;
    if (mAIState == WINDUP && static_cast<int>(mAITimer * 10.0f) % 2 == 0) tint = RED;

    // Render the texture on screen
    DrawTexturePro(
        mTexture,
        textureArea, destinationArea, originOffset,
        mAngle, tint
    );

    // displayCollider();
}
