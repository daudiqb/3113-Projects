#ifndef ENTITY_H
#define ENTITY_H

#include "Map.h"

enum Direction    { LEFT, UP, RIGHT, DOWN              }; // For walking
enum EntityStatus { ACTIVE, INACTIVE                   };
enum EntityType   { PLAYER, BLOCK, PLATFORM, NPC, NONE };
enum AIType       { WANDERER, FOLLOWER, LERPER, CRAWLER, BOSS, CHARGER, ZAPPER };
enum AIState      { WALKING, IDLE, FOLLOWING, WINDUP, ATTACKING, RECOVERING, STUNNED, HURT, DYING };

class Entity
{
private:
    Vector2 mPosition;
    Vector2 mMovement;
    Vector2 mVelocity;
    Vector2 mAcceleration;

    Vector2 mScale;
    Vector2 mColliderDimensions;

    Texture2D   mTexture;
    TextureType mTextureType;
    Vector2     mSpriteSheetDimensions;

    std::map<Direction, std::vector<int>> mAnimationAtlas;
    std::vector<int>                      mAnimationIndices;
    Direction                             mDirection;
    int                                   mFrameSpeed;

    int   mCurrentFrameIndex = 0;
    float mAnimationTime     = 0.0f;

    int   mSpeed;
    float mAngle;

    bool mIsCollidingTop    = false;
    bool mIsCollidingBottom = false;
    bool mIsCollidingRight  = false;
    bool mIsCollidingLeft   = false;

    EntityStatus mEntityStatus = ACTIVE;
    EntityType   mEntityType;

    AIType  mAIType;
    AIState mAIState;
    
    float mFlashTimer = 0.0f;

    float mLerpFactor = 2.0f;

    int mHealth = 1;
    float mAITimer = 0.0f;
    float mDetourTimer = 0.0f;

    void checkCollisionY(Entity *collidableEntities, int collisionCheckCount);
    void checkCollisionY(Map *map);

    void checkCollisionX(Entity *collidableEntities, int collisionCheckCount);
    void checkCollisionX(Map *map);

    void resetColliderFlags()
    {
        mIsCollidingTop = false;
        mIsCollidingBottom = false;
        mIsCollidingRight = false;
        mIsCollidingLeft = false;
    }

    void animate(float deltaTime);
    void AIActivate(Entity *target, Map *map, float deltaTime);
    void AIWander(Map *map);
    void AIFollow(Entity *target);
    void AILerp(Entity *target, float deltaTime);
    void AICrawl(Entity *target, float deltaTime);
    void AIBoss(Entity *target, float deltaTime);
    void AICharge(Entity *target, float deltaTime);
    void AIZap(Entity *target, float deltaTime);
    void walkAroundRocks(float xDistance, float deltaTime);

public:
    static constexpr int DEFAULT_SIZE = 250;
    static constexpr int DEFAULT_SPEED = 200;
    static constexpr int DEFAULT_FRAME_SPEED = 14;
    static constexpr float Y_COLLISION_THRESHOLD = 0.5f;
    static constexpr float FLASH_INTERVAL = 0.1f;
    static constexpr float FOLLOW_DEAD_ZONE = 8.0f;

    static constexpr float CRAWL_WINDUP_TIME = 0.6f,
                           CRAWL_ATTACK_TIME = 0.3f,
                           CRAWL_RECOVER_TIME = 0.4f,
                           CRAWL_DETOUR_TIME = 0.4f,
                           CRAWL_REST_TIME = 1.0f,
                           CRAWL_ATTACK_RANGE = 140.0f,
                           CRAWL_ATTACK_HEIGHT = 50.0f;
    
    static constexpr float BOSS_MOVE_TIME = 1.8f,
                           BOSS_WINDUP_TIME = 0.9f,
                           BOSS_RECOVER_TIME  = 0.9f,
                           BOSS_KEEP_AWAY = 300.0f,
                           BOSS_SLAM_RANGE = 220.0f;

    static constexpr float CHARGE_WINDUP_TIME = 0.7f,
                           CHARGE_ATTACK_TIME = 0.45f,
                           CHARGE_RECOVER_TIME = 0.8f,
                           CHARGE_COOLDOWN = 1.2f,
                           CHARGE_RANGE = 260.0f,
                           CHARGE_LUNGE_POWER = 4.0f;

    static constexpr float ZAP_WINDUP_TIME = 0.7f,
                           ZAP_ATTACK_TIME = 0.4f,
                           ZAP_RECOVER_TIME = 0.6f,
                           ZAP_COOLDOWN = 1.6f,
                           ZAP_DISTANCE = 330.0f;

    Entity();
    Entity(
        Vector2     position,
        Vector2     scale,
        const char *textureFilepath,
        EntityType  entityType
    );
    Entity(
        Vector2                               position,
        Vector2                               scale,
        const char                           *textureFilepath,
        TextureType                           textureType,
        Vector2                               spriteSheetDimensions,
        std::map<Direction, std::vector<int>> animationAtlas,
        EntityType                            entityType
    );
    ~Entity();

    void update(
        float   deltaTime,
        Entity *player,
        Map    *map,
        Entity *collidableEntities,
        int     collisionCheckCount
    );
    void render();
    void normaliseMovement() { Normalise(&mMovement); }

    void activate()   { mEntityStatus = ACTIVE;    }
    void deactivate() { mEntityStatus = INACTIVE;  }
    void displayCollider();

    bool isActive() { return mEntityStatus == ACTIVE; }
    
    void startFlashing(float duration) { mFlashTimer = duration;    }
    bool isFlashing() const            { return mFlashTimer > 0.0f; }
    
    bool isColliding(Entity *other) const;

    void moveUp()    { mMovement.y = -1;                     }
    void moveDown()  { mMovement.y =  1;                     }
    void moveLeft()  { mMovement.x = -1; mDirection = LEFT;  }
    void moveRight() { mMovement.x =  1; mDirection = RIGHT; }

    void resetMovement() { mMovement = { 0.0f, 0.0f }; }
    void resetAnimation() { mCurrentFrameIndex = 0; mAnimationTime = 0.0f; }

    Vector2     getPosition()              const { return mPosition;              }
    Vector2     getMovement()              const { return mMovement;              }
    Vector2     getVelocity()              const { return mVelocity;              }
    Vector2     getAcceleration()          const { return mAcceleration;          }
    Vector2     getScale()                 const { return mScale;                 }
    Vector2     getColliderDimensions()    const { return mColliderDimensions;    }
    Vector2     getSpriteSheetDimensions() const { return mSpriteSheetDimensions; }
    Texture2D   getTexture()               const { return mTexture;               }
    TextureType getTextureType()           const { return mTextureType;           }
    Direction   getDirection()             const { return mDirection;             }
    int         getFrameSpeed()            const { return mFrameSpeed;            }
    int         getCurrentFrame()          const { return mCurrentFrameIndex;     }
    int         getSpeed()                 const { return mSpeed;                 }
    float       getAngle()                 const { return mAngle;                 }
    EntityType  getEntityType()            const { return mEntityType;            }
    AIType      getAIType()                const { return mAIType;                }
    AIState     getAIState()               const { return mAIState;               }
    int         getHealth()                const { return mHealth;                }

    bool isCollidingTop()    const { return mIsCollidingTop;    }
    bool isCollidingBottom() const { return mIsCollidingBottom; }

    std::map<Direction, std::vector<int>> getAnimationAtlas() const { return mAnimationAtlas; }

    void setPosition(Vector2 newPosition)
        { mPosition = newPosition;                 }
    void setMovement(Vector2 newMovement)
        { mMovement = newMovement;                 }
    void setAcceleration(Vector2 newAcceleration)
        { mAcceleration = newAcceleration;         }
    void setScale(Vector2 newScale)
        { mScale = newScale;                       }
    void setTexture(const char *textureFilepath)
        { mTexture = LoadTexture(textureFilepath); }
    void setColliderDimensions(Vector2 newDimensions)
        { mColliderDimensions = newDimensions;     }
    void setSpriteSheetDimensions(Vector2 newDimensions)
        { mSpriteSheetDimensions = newDimensions;  }
    void setSpeed(int newSpeed)
        { mSpeed = newSpeed;                       }
    void setFrameSpeed(int newSpeed)
        { mFrameSpeed = newSpeed;                  }
    void setAngle(float newAngle)
        { mAngle = newAngle;                       }
    void setEntityType(EntityType entityType)
        { mEntityType = entityType;                }
    void setAIState(AIState newState)
        { mAIState = newState;                     }
    void setAIType(AIType newType)
        { mAIType = newType;                       }
    void setLerpFactor(float newFactor)
        { mLerpFactor = newFactor;                 }
    void setVelocity(Vector2 newVelocity)
        { mVelocity = newVelocity;                 }
    void setHealth(int newHealth)
        { mHealth = newHealth;                     }
    void setAITimer(float newTime)
        { mAITimer = newTime;                      }
        
    // swap to another animation (idle, run, attack...) and play it from its first frame
    void setAnimationAtlas(std::map<Direction, std::vector<int>> newAtlas)
    {
        mAnimationAtlas   = newAtlas;
        mAnimationIndices = mAnimationAtlas.at(mDirection);
        resetAnimation();
    }
    void setDirection(Direction newDirection)
    {
        mDirection = newDirection;

        if (mTextureType == ATLAS)
            mAnimationIndices = mAnimationAtlas.at(mDirection);
    }
};

#endif // ENTITY_H
