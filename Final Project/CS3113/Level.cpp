#include "Level.h"

Level::Level(Vector2 origin, const char *bgHexCode, const StageData *stage, SceneID nextScene, RunState *run)
    : Scene{ origin, bgHexCode }
{
    mStage     = stage;
    mNextScene = nextScene;
    mRun       = run;
}

Level::~Level() { shutdown(); }

void Level::initialise()
{
    mGameState.nextSceneID = NO_SCENE;
    // the origin is the centre of the map, so half the map size puts its top-left corner at (0, 0)
    Vector2 mapOrigin = {
        LEVEL_WIDTH  * TILE_DIMENSION / 2.0f,
        LEVEL_HEIGHT * TILE_DIMENSION / 2.0f
    };

    // Map
    mGameState.map = new Map(
        LEVEL_WIDTH, LEVEL_HEIGHT,              // map grid cols & rows
        mLevelData,                             // grid data
        "assets/game/tiles/walls_tileset.png",  // texture filepath
        TILE_DIMENSION,                         // tile size
        6, 2,                                   // texture cols & rows
        mapOrigin                               // in-game origin
    );

    // PLAyer
    Vector2 playerScale = { 110.0f * SPRITE_SCALE, 94.0f * SPRITE_SCALE };

    mGameState.player = new Entity(
        { 13.0f * TILE_DIMENSION, 9.5f * TILE_DIMENSION }, // position, middle of the arena
        playerScale,                                       // scale
        "assets/game/characters/hero_blue.png",            // texture file address
        ATLAS,                                             // single image or atlas?
        { 12, 20 },                                        // atlas dimensions (rows, cols),
        mIdleAnimation,                                    // start with the idle animation
        PLAYER                                             // entity type
    );

    mGameState.player->setColliderDimensions({ 15.0f * SPRITE_SCALE, 33.0f * SPRITE_SCALE });
    mGameState.player->setSpeed(PLAYER_SPEED);
    mGameState.player->setFrameSpeed(IDLE_FRAME_SPEED);

    mPlayerIsRunning = false;
    mSwordHitbox = new Entity();
    mSwordHitbox->setColliderDimensions({ SWORD_REACH, SWORD_HEIGHT });
    mSwordHitbox->deactivate();

    mPlayerAction = PLAYER_FREE;
    mComboQueued  = false;

    mLightSwingSound = LoadSound("assets/game/sfx/swing_light_1.wav");
    mHeavySwingSound = LoadSound("assets/game/sfx/swing_heavy_1.wav");

    // enemies!!
    int slot = 0;
    for (int type = 0; type < ENEMY_TYPE_COUNT; type++)
    {
        EnemyInfo info = ENEMY_INFO[type];

        for (int k = 0; k < info.slots; k++)
        {
            mEnemies[slot] = new Entity(
                { 0.0f, 0.0f },                                            // position (set when it spawns)
                { info.cell.x * SPRITE_SCALE, info.cell.y * SPRITE_SCALE }, // scale
                info.texture,                                              // texture file address
                ATLAS,                                                     // single image or atlas?
                info.sheet,                                                // atlas dimensions (rows, cols)
                mEnemyWalk[type],                                          // actual atlas
                NPC                                                        // entity type
            );

            mEnemies[slot]->setColliderDimensions({ info.body.x * SPRITE_SCALE, info.body.y * SPRITE_SCALE });
            mEnemies[slot]->setFrameSpeed(ENEMY_FRAME_SPEED);
            mEnemies[slot]->setAIType(info.ai);
            mEnemies[slot]->deactivate();

            mEnemyType[slot]       = type;
            mEnemyLastState[slot]  = FOLLOWING;
            mEnemyStrikeDone[slot] = false;
            mEnemyHitBySwing[slot] = -1;
            slot++;
        }
    }

    mClangSpark = makeEffect("assets/game/effects/metal_clang.png", { 58.0f, 44.0f }, SPRITE_SCALE,
                             { 2, 8 }, mClangAnimation, 17);
    mClangTimer = 0.0f;
    mClangSound = LoadSound("assets/game/sfx/block_1.wav");

    mEnemyHitbox = new Entity();
    mEnemyHitbox->setColliderDimensions({ Entity::CRAWL_ATTACK_RANGE, CRAWLER_WHIP_HEIGHT });

    mSwingNumber  = 0;
    mGameState.playerHealth    = PLAYER_MAX_HEALTH;
    mGameState.playerMaxHealth = PLAYER_MAX_HEALTH;

    mWarningSound    = LoadSound("assets/game/sfx/charge_ready.wav");
    mEnemyHitSound   = LoadSound("assets/game/sfx/hit_droid_1.wav");
    mEnemyDeathSound = LoadSound("assets/game/sfx/death_alien.wav");
    mPlayerHurtSound = LoadSound("assets/game/sfx/player_hurt_1.wav");

    // parry affects!
    // shield buddble
    mShieldBubble = new Entity(
        mGameState.player->getPosition(),                       // position (moved onto the droid every update)
        { 88.0f * SPRITE_SCALE, 64.0f * SPRITE_SCALE },         // scale
        "assets/game/effects/energy_shield.png",                // texture file address
        ATLAS,                                                  // single image or atlas?
        { 2, 8 },                                               // atlas dimensions (rows, cols)
        mShieldBubbleAnimation,                                 // actual atlas
        NONE                                                    // entity type
    );
    mShieldBubble->setFrameSpeed(LOOP_FRAME_SPEED);
    mShieldBubble->deactivate();

    // shield bubble disappearing
    mShieldBreak = new Entity(
        mGameState.player->getPosition(),
        { 88.0f * SPRITE_SCALE, 64.0f * SPRITE_SCALE },
        "assets/game/effects/shield_hit.png",
        ATLAS,
        { 2, 8 },
        mShieldBreakAnimation,
        NONE
    );

    mShieldBreak->setFrameSpeed(EFFECT_FRAME_SPEED);
    mShieldBreak->deactivate();

    // sparks for a good parry!
    mParrySpark = new Entity(
        mGameState.player->getPosition(),
        { 96.0f * SPRITE_SCALE, 80.0f * SPRITE_SCALE },
        "assets/game/effects/parry.png",
        ATLAS,
        { 2, 8 },
        mParrySparkAnimation,
        NONE
    );

    mParrySpark->setFrameSpeed(EFFECT_FRAME_SPEED);
    mParrySpark->deactivate();

    // stars shown above the enemies
    mStunStars = new Entity(
        mGameState.player->getPosition(),
        { 48.0f * SPRITE_SCALE, 32.0f * SPRITE_SCALE },
        "assets/game/effects/stun_stars.png",
        ATLAS,
        { 2, 8 },
        mStunStarsAnimation,
        NONE
    );

    mStunStars->setFrameSpeed(LOOP_FRAME_SPEED);
    mParryTimer       = 0.0f;
    mParryCooldown    = 0.0f;
    mShieldBreakTimer = 0.0f;
    mParrySparkTimer  = 0.0f;

    mShieldUpSound    = LoadSound("assets/game/sfx/shield_up.wav");
    mParrySound       = LoadSound("assets/game/sfx/parry_1.wav");
    mShieldBreakSound = LoadSound("assets/game/sfx/shield_break.wav");

    mDeathTimer       = 0.0f;
    mPlayerDeathSound = LoadSound("assets/game/sfx/death_droid_2.wav");

    // the spawner for the enemies
    mSpawnBeam = new Entity(
        mGameState.player->getPosition(),
        { 48.0f * SPRITE_SCALE, 72.0f * SPRITE_SCALE },
        "assets/game/effects/teleport_beam.png",
        ATLAS,
        { 2, 8 },
        mSpawnBeamAnimation,
        NONE
    );

    mSpawnBeam->setFrameSpeed(EFFECT_FRAME_SPEED);
    mSpawnBeam->deactivate();
    mSpawnBeamTimer = 0.0f;

    mSpawnSound     = LoadSound("assets/game/sfx/zap_small.wav");
    mWaveClearSound = LoadSound("assets/game/sfx/ui_select.wav");

    // pod boss nad the firing he does
    mPod = new Entity(
        { POD_X * TILE_DIMENSION, POD_Y * TILE_DIMENSION }, // position
        { 74.0f * SPRITE_SCALE, 69.0f * SPRITE_SCALE },     // scale
        mStage->pod,                                        // texture file address
        NONE                                                // entity type
    );
    
    mPod->setColliderDimensions({ 40.0f * SPRITE_SCALE, 40.0f * SPRITE_SCALE });
    BossInfo info = mStage->boss;

    mBoss = new Entity(
        { 0.0f, 0.0f },                                         // position (set when it arrives)
        { info.cell.x * info.scale, info.cell.y * info.scale }, // scale
        info.texture,                                           // texture file address
        ATLAS,                                                  // single image or atlas?
        info.sheet,                                             // atlas dimensions (rows, cols)
        mStage->bossIdle,                                       // actual atlas
        NPC                                                     // entity type
    );

    mBoss->setColliderDimensions({ info.body.x * info.scale, info.body.y * info.scale });
    mBoss->setSpeed(info.speed);
    mBoss->setFrameSpeed(info.frameSpeed);
    mBoss->setAIType(BOSS);
    mBoss->setHealth(info.health);
    mBoss->deactivate();

    for (int i = 0; i < mStage->decorationCount; i++)
    {
        Decoration decoration = mStage->decorations[i];

        mDecorations[i] = new Entity(
            { decoration.tile.x * TILE_DIMENSION, decoration.tile.y * TILE_DIMENSION },  // position
            { decoration.size.x * SPRITE_SCALE, decoration.size.y * SPRITE_SCALE },      // scale
            decoration.texture,                                                          // texture file address
            NONE                                                                         // entity type
        );
    }

    Ambient ambient = mStage->ambient;
    std::vector<int> frames;
    for (int frame = 0; frame < ambient.frames; frame++) frames.push_back(frame);

    std::map<Direction, std::vector<int>> loop = { { RIGHT, frames } };

    mAmbient = makeEffect(ambient.texture, ambient.cell, ambient.scale, ambient.sheet, loop, ambient.frameSpeed);
    mAmbient->activate(); // always on

    mBossLastState  = IDLE;
    mBossHitBySwing = -1;
    mBossCalledHelp = false;
    mShotsLeft      = 0;
    mShotTimer      = 0.0f;
    mBossTimer      = 0.0f;
    mGameState.bossHealth = 0;

    // a pool of shots all off until boss fires
    for (int i = 0; i < BOLT_COUNT; i++) {
        mBolts[i] = makeEffect("assets/game/effects/boss_bolt.png", { 56.0f, 48.0f }, BOLT_SCALE,
                               { 1, 7 }, mBoltAnimation, EFFECT_FRAME_SPEED);
        mBolts[i]->setColliderDimensions({ BOLT_SIZE, BOLT_SIZE });
        mBolts[i]->setSpeed(BOLT_SPEED);
        mBoltReflected[i] = false;
    }

    mBoltBurst     = makeEffect("assets/game/effects/boss_bolt.png", { 56.0f, 48.0f }, BOLT_SCALE,
                                { 1, 7 }, mBoltBurstAnimation, EFFECT_FRAME_SPEED);
    mBeaconPulse   = makeEffect("assets/game/effects/emp_pulse.png", { 120.0f, 120.0f }, SPRITE_SCALE,
                                { 2, 8 }, mBeaconPulseAnimation, EFFECT_FRAME_SPEED);
    mBossExplosion = makeEffect("assets/game/effects/mech_explosion.png", { 120.0f, 128.0f }, SPRITE_SCALE,
                                { 3, 8 }, mExplosionAnimation, 14);
    mExitAura      = makeEffect("assets/game/effects/power_up_aura.png", { 56.0f, 56.0f }, SPRITE_SCALE,
                                { 2, 8 }, mExitAuraAnimation, 14);
    mSlamWave      = makeEffect("assets/game/effects/shockwave_ring.png", { 120.0f, 52.0f }, BOSS_SCALE,
                                { 2, 8 }, mSlamWaveAnimation, 14);
    mSlamWaveTimer = 0.0f;
    mBossSlamming  = false;
    mSlamSound     = LoadSound("assets/game/sfx/hit_droid_2.wav");

    mBoltBurstTimer     = 0.0f;
    mBeaconPulseTimer   = 0.0f;
    mBossExplosionTimer = 0.0f;

    mBeaconSound    = LoadSound("assets/game/sfx/lightning.wav");
    mBossShotSound  = LoadSound("assets/game/sfx/mecha_shot.wav");
    mBossHitSound   = LoadSound("assets/game/sfx/boss_hit.wav");
    mBossDeathSound = LoadSound("assets/game/sfx/boss_death.wav");
    mPodOpenSound   = LoadSound("assets/game/sfx/pod_open.wav");

    // dash and the card upgrades
    mPlayerSpeed      = PLAYER_SPEED;
    mDamageMultiplier = 1.0f;
    mParryWindow      = PARRY_WINDOW;
    mCooldownFactor   = 1.0f;

    mDashDust = makeEffect("assets/game/effects/dash_dust.png", { 68.0f, 32.0f }, SPRITE_SCALE,
                           { 2, 8 }, mDashDustAnimation, EFFECT_FRAME_SPEED);
    mDashDustTimer  = 0.0f;
    mDashTimer      = 0.0f;
    mDashSound      = LoadSound("assets/game/sfx/dash.wav");

    // special abilty the dash to start with
    mAbility             = ABILITY_DASH;
    mAbilityCooldown     = 0.0f;
    mAbilityCooldownFull = 1.0f;
    mAbilityKeyWasDown   = false;
    mGameState.abilityName  = ABILITIES[ABILITY_DASH].name;
    mGameState.abilityIcon  = ABILITIES[ABILITY_DASH].icon;
    mGameState.abilityReady = 1.0f;

    for (int i = 0; i < STORM_TARGETS; i++) {
        mStormStrikes[i] = makeEffect("assets/game/effects/lightning_strike.png", { 96.0f, 128.0f },
                                      SPRITE_SCALE, { 3, 8 }, mStormAnimation, 20);
        mStormTimers[i]  = 0.0f;
    }
    
    mNovaBlast  = makeEffect("assets/game/effects/small_explosion.png", { 64.0f, 64.0f }, NOVA_SCALE,
                             { 2, 8 }, mNovaAnimation, EFFECT_FRAME_SPEED);
    mNovaTimer  = 0.0f;
    mStormSound = LoadSound("assets/game/sfx/lightning.wav");
    mNovaSound  = LoadSound("assets/game/sfx/shield_break.wav");

    mPickingUpgrade = false;
    mCardTexture    = LoadTexture("assets/game/ui/cards/card_frame_blank_blue.png");
    mAbilityCardTexture = LoadTexture("assets/game/ui/cards/card_frame_blank_purple.png");
    mIconTexture    = LoadTexture("assets/game/ui/icons/icons_set01.png");
    mCardMoveSound  = LoadSound("assets/game/sfx/ui_move.wav");

    // charged heavy and the game difficulty
    mChargeAura = makeEffect("assets/game/effects/power_up_aura.png", { 56.0f, 56.0f }, SPRITE_SCALE,
                             { 2, 8 }, mChargeAuraAnimation, 14);
    mChargeAura->activate();
    mChargeTimer  = 0.0f;
    mChargeTime = CHARGE_TIME;
    mChargeReady = false;
    mChargedSwing = false;
    mChargeReadySound = LoadSound("assets/game/sfx/zap_small_2.wav");
    mSiphonAmount = 0;
    mGameState.survivalTime = 0.0f;
    mGameState.difficulty   = 1;
    mGameState.parryCount   = 0;

    loadRun();
    startStage();
}

void Level::update(float deltaTime)
{
    UpdateMusicStream(mGameState.bgm);
    if (mPlayerAction == PLAYER_DEAD) {
        updateDeath(deltaTime);
        return;
    }

    if (mPickingUpgrade) {
        updateUpgradePick(deltaTime);
        return;
    }

    if (mBannerTimer > 0.0f) mBannerTimer -= deltaTime;

    mGameState.survivalTime += deltaTime;
    mGameState.difficulty = 1 + static_cast<int>(mGameState.survivalTime / DIFFICULTY_STEP);

    bool lightKeyDown = IsKeyDown(KEY_J);
    bool heavyKeyDown = IsKeyDown(KEY_I);

    bool lightPressed = lightKeyDown && !mLightKeyWasDown;
    bool heavyPressed = heavyKeyDown && !mHeavyKeyWasDown;

    mLightKeyWasDown = lightKeyDown;
    mHeavyKeyWasDown = heavyKeyDown;

    bool parryKeyDown = IsKeyDown(KEY_K);
    bool parryPressed = parryKeyDown && !mParryKeyWasDown;
    mParryKeyWasDown = parryKeyDown;

    bool abilityKeyDown = IsKeyDown(KEY_L);
    bool abilityPressed = abilityKeyDown && !mAbilityKeyWasDown;
    mAbilityKeyWasDown = abilityKeyDown;

    if (mParryCooldown > 0.0f) mParryCooldown -= deltaTime;
    if (mAbilityCooldown > 0.0f) mAbilityCooldown -= deltaTime;

    mGameState.abilityName = ABILITIES[mAbility].name;
    mGameState.abilityIcon = ABILITIES[mAbility].icon;
    mGameState.abilityReady = 1.0f;
    if (mAbilityCooldown > 0.0f) mGameState.abilityReady = 1.0f - mAbilityCooldown / mAbilityCooldownFull;

    if (parryPressed && mPlayerAction != PLAYER_PARRY && mPlayerAction != PLAYER_DASH &&
        mParryCooldown <= 0.0f) {
        startParry();
    } else if (abilityPressed && mPlayerAction == PLAYER_FREE && mAbilityCooldown <= 0.0f) {
        useAbility();
    } else if (mPlayerAction == PLAYER_FREE) {
        if (lightPressed)      startAttack(PLAYER_LIGHT_1);
        else if (heavyPressed) startCharging();
    } else if ((mPlayerAction == PLAYER_LIGHT_1 || mPlayerAction == PLAYER_LIGHT_2) && lightPressed) {
        mComboQueued = true;
    }

    if (mPlayerAction != PLAYER_FREE) {
        mGameState.player->resetMovement();
        mGameState.player->setDirection(mAttackDirection);
    
        if (mPlayerAction == PLAYER_DASH) mGameState.player->setMovement(mDashDirection);

    } else {
        bool isMoving = GetLength(mGameState.player->getMovement()) > 0.0f;

        if (isMoving && !mPlayerIsRunning) {
            mGameState.player->setAnimationAtlas(mRunAnimation);
            mGameState.player->setFrameSpeed(RUN_FRAME_SPEED);
            mPlayerIsRunning = true;
        } else if (!isMoving && mPlayerIsRunning) {
            mGameState.player->setAnimationAtlas(mIdleAnimation);
            mGameState.player->setFrameSpeed(IDLE_FRAME_SPEED);
            mPlayerIsRunning = false;
        }
    }

    mGameState.player->update(
        deltaTime,      // delta time / fixed timestep
        nullptr,        // player
        mGameState.map, // map
        mPod,           // collidable entities (the droid can't walk through the pod)
        1               // col. entity count
    );

    if (mPlayerAction == PLAYER_PARRY) updateParry(deltaTime);
    else if (mPlayerAction == PLAYER_DASH) updateDash(deltaTime);
    else if (mPlayerAction == PLAYER_CHARGING) updateCharging(deltaTime);
    else if (mPlayerAction != PLAYER_FREE) updateAttack();

    if (mStagePhase == PHASE_WAVES) updateWaves(deltaTime);
    else updateBoss(deltaTime);

    updateEnemies(deltaTime);
    updateBolts(deltaTime);
    checkSwordHits();
    checkBossHits();
    updateEffects(deltaTime);
}

void Level::render()
{
    ClearBackground(ColorFromHex(mBGColourHexCode));

    Map *map = mGameState.map;
    DrawRectangle(static_cast<int>(map->getLeftBoundary()), static_cast<int>(map->getTopBoundary()),
                  static_cast<int>(map->getRightBoundary() - map->getLeftBoundary()),
                  static_cast<int>(map->getBottomBoundary() - map->getTopBoundary()),
                  ColorFromHex(mBGColourHexCode));

    mGameState.map->render();

    for (int i = 0; i < mStage->decorationCount; i++) mDecorations[i]->render();

    for (int spot = 0; spot < mStage->ambientCount; spot++) {
        mAmbient->setPosition({ mStage->ambientTiles[spot].x * TILE_DIMENSION,
                                mStage->ambientTiles[spot].y * TILE_DIMENSION });
        mAmbient->render();
    }

    mPod->render();
    mExitAura->render();
    mBeaconPulse->render();
    mSlamWave->render();

    for (int i = 0; i < ENEMY_COUNT; i++) mEnemies[i]->render();
    mBoss->render();
    mSpawnBeam->render();

    // stars over the boss when a reflected shot stunned it
    if (mBoss->isActive() && mBoss->getAIState() == STUNNED) {
        mStunStars->setPosition({
            mBoss->getPosition().x,
            mBoss->getPosition().y + BOSS_STARS_OFFSET_Y
        });
        mStunStars->render();
    }

    // stars on parried enemies
    for (int i = 0; i < ENEMY_COUNT; i++) {
        if (!mEnemies[i]->isActive() || mEnemies[i]->getAIState() != STUNNED) continue;

        mStunStars->setPosition({
            mEnemies[i]->getPosition().x,
            mEnemies[i]->getPosition().y + STARS_OFFSET_Y
        });
        mStunStars->render();
    }

    mGameState.player->render();
    mShieldBubble->render();
    mShieldBreak->render();
    mParrySpark->render();

    for (int i = 0; i < BOLT_COUNT; i++) mBolts[i]->render();
    mBoltBurst->render();
    mBossExplosion->render();
    mClangSpark->render();

    // blue bar for when missin parry and cooldown
    if (mParryCooldown > 0.0f) {
        float ready = 1.0f - mParryCooldown / PARRY_COOLDOWN;

        int barX = static_cast<int>(mGameState.player->getPosition().x - COOLDOWN_BAR_WIDTH / 2.0f);
        int barY = static_cast<int>(mGameState.player->getPosition().y + 60.0f);

        DrawRectangle(barX, barY, static_cast<int>(COOLDOWN_BAR_WIDTH), 6, DARKGRAY);
        DrawRectangle(barX, barY, static_cast<int>(COOLDOWN_BAR_WIDTH * ready), 6, SKYBLUE);
    }

    // orange bar for ability usage
    if (mAbilityCooldown > 0.0f) {
        float ready = 1.0f - mAbilityCooldown / mAbilityCooldownFull;

        int barX = static_cast<int>(mGameState.player->getPosition().x - COOLDOWN_BAR_WIDTH / 2.0f);
        int barY = static_cast<int>(mGameState.player->getPosition().y + 70.0f);

        DrawRectangle(barX, barY, static_cast<int>(COOLDOWN_BAR_WIDTH), 6, DARKGRAY);
        DrawRectangle(barX, barY, static_cast<int>(COOLDOWN_BAR_WIDTH * ready), 6, ORANGE);
    }

    mDashDust->render();
    mNovaBlast->render();

    for (int i = 0; i < STORM_TARGETS; i++) mStormStrikes[i]->render();

    if (mPlayerAction == PLAYER_CHARGING) {
        float charged = mChargeTimer / mChargeTime;
        if (charged > 1.0f) charged = 1.0f;

        int barX = static_cast<int>(mGameState.player->getPosition().x - COOLDOWN_BAR_WIDTH / 2.0f);
        int barY = static_cast<int>(mGameState.player->getPosition().y + 80.0f);

        DrawRectangle(barX, barY, static_cast<int>(COOLDOWN_BAR_WIDTH), 6, DARKGRAY);
        DrawRectangle(barX, barY, static_cast<int>(COOLDOWN_BAR_WIDTH * charged), 6, YELLOW);

        if (mChargeReady) mChargeAura->render();
    }
}


void Level::shutdown()
{
    delete mGameState.player;
    mGameState.player = nullptr;
    delete mGameState.map;
    mGameState.map = nullptr;

    UnloadMusicStream(mGameState.bgm);
    mGameState.bgm = {};

    delete mSwordHitbox;
    mSwordHitbox = nullptr;

    UnloadSound(mLightSwingSound);
    mLightSwingSound = {};
    UnloadSound(mHeavySwingSound);
    mHeavySwingSound = {};

    for (int i = 0; i < ENEMY_COUNT; i++) {
        delete mEnemies[i];
        mEnemies[i] = nullptr;
    }

    delete mEnemyHitbox;
    mEnemyHitbox = nullptr;

    UnloadSound(mWarningSound);
    mWarningSound = {};
    UnloadSound(mEnemyHitSound);
    mEnemyHitSound = {};
    UnloadSound(mEnemyDeathSound);
    mEnemyDeathSound = {};
    UnloadSound(mPlayerHurtSound);
    mPlayerHurtSound = {};

    delete mShieldBubble;
    mShieldBubble = nullptr;
    delete mShieldBreak;
    mShieldBreak = nullptr;
    delete mParrySpark;
    mParrySpark = nullptr;
    delete mStunStars;
    mStunStars = nullptr;

    UnloadSound(mShieldUpSound);
    mShieldUpSound = {};
    UnloadSound(mParrySound);
    mParrySound = {};
    UnloadSound(mShieldBreakSound);
    mShieldBreakSound = {};
    UnloadSound(mPlayerDeathSound);
    mPlayerDeathSound = {};

    delete mSpawnBeam;
    mSpawnBeam = nullptr;

    UnloadSound(mSpawnSound);
    mSpawnSound = {};
    UnloadSound(mWaveClearSound);
    mWaveClearSound = {};

    delete mPod;
    mPod = nullptr;
    delete mBoss;
    mBoss = nullptr;
    delete mAmbient;
    mAmbient = nullptr;

    for (int i = 0; i < MAX_DECORATIONS; i++) {
        delete mDecorations[i];
        mDecorations[i] = nullptr;
    }

    for (int i = 0; i < BOLT_COUNT; i++) {
        delete mBolts[i];
        mBolts[i] = nullptr;
    }

    delete mBoltBurst;
    mBoltBurst = nullptr;
    delete mBeaconPulse;
    mBeaconPulse = nullptr;
    delete mBossExplosion;
    mBossExplosion = nullptr;
    delete mExitAura;
    mExitAura = nullptr;

    delete mSlamWave;
    mSlamWave = nullptr;
    UnloadSound(mSlamSound);
    mSlamSound = {};

    UnloadSound(mBeaconSound);
    mBeaconSound = {};
    UnloadSound(mBossShotSound);
    mBossShotSound = {};
    UnloadSound(mBossHitSound);
    mBossHitSound = {};
    UnloadSound(mBossDeathSound);
    mBossDeathSound = {};
    UnloadSound(mPodOpenSound);
    mPodOpenSound = {};

    delete mDashDust;
    mDashDust = nullptr;
    UnloadSound(mDashSound);
    mDashSound = {};

    for (int i = 0; i < STORM_TARGETS; i++)
    {
        delete mStormStrikes[i];
        mStormStrikes[i] = nullptr;
    }
    delete mNovaBlast;
    mNovaBlast = nullptr;
    UnloadSound(mStormSound);
    mStormSound = {};
    UnloadSound(mNovaSound);
    mNovaSound = {};
    UnloadTexture(mAbilityCardTexture);
    mAbilityCardTexture = {};

    UnloadTexture(mCardTexture);
    mCardTexture = {};
    UnloadTexture(mIconTexture);
    mIconTexture = {};
    UnloadSound(mCardMoveSound);
    mCardMoveSound = {};

    delete mClangSpark;
    mClangSpark = nullptr;
    UnloadSound(mClangSound);
    mClangSound = {};
    delete mChargeAura;
    mChargeAura = nullptr;
    UnloadSound(mChargeReadySound);
    mChargeReadySound = {};
}

void Level::startAttack(PlayerAction action)
{
    mPlayerAction = action;
    mComboQueued = false;
    mChargedSwing = false;
    mOnLastFrame = false;
    mSwingNumber++;
    mAttackDirection = mGameState.player->getDirection();

    switch (action) {
    case PLAYER_LIGHT_1:
        mGameState.player->setAnimationAtlas(mLight1Animation);
        PlaySound(mLightSwingSound);
        break;
    case PLAYER_LIGHT_2:
        mGameState.player->setAnimationAtlas(mLight2Animation);
        PlaySound(mLightSwingSound);
        break;
    case PLAYER_LIGHT_3:
        mGameState.player->setAnimationAtlas(mLight1Animation);
        PlaySound(mHeavySwingSound);
        break;
    case PLAYER_HEAVY:
        mGameState.player->setAnimationAtlas(mHeavyAnimation);
        PlaySound(mHeavySwingSound);
        break;
    default:
        break;
    }

    if (action == PLAYER_HEAVY) mGameState.player->setFrameSpeed(HEAVY_FRAME_SPEED);
    else mGameState.player->setFrameSpeed(ATTACK_FRAME_SPEED);
}

void Level::updateAttack()
{
    // check the slash frame and start from the last one
    int hitFrame  = LIGHT_1_HIT_FRAME;
    int lastFrame = LIGHT_1_LAST_FRAME;

    switch (mPlayerAction) {
    case PLAYER_LIGHT_2:
        hitFrame = LIGHT_2_HIT_FRAME;
        lastFrame = LIGHT_2_LAST_FRAME;
        break;
    case PLAYER_HEAVY:
        hitFrame = HEAVY_HIT_FRAME;
        lastFrame = HEAVY_LAST_FRAME;
        break;
    default:
        break;
    }

    int frame = mGameState.player->getCurrentFrame();

    if (frame >= hitFrame && frame <= hitFrame + 1) {
        float facing = 1.0f;
        if (mAttackDirection == LEFT) facing = -1.0f;

        mSwordHitbox->setPosition({
            mGameState.player->getPosition().x + facing * SWORD_REACH / 2.0f,
            mGameState.player->getPosition().y
        });
        mSwordHitbox->activate();
    }
    else mSwordHitbox->deactivate();

    // attack animation
    if (frame == lastFrame) mOnLastFrame = true;
    else if (mOnLastFrame)
    {
        mSwordHitbox->deactivate();

        if (mPlayerAction == PLAYER_LIGHT_1 && mComboQueued) {
            startAttack(PLAYER_LIGHT_2);
        } else if (mPlayerAction == PLAYER_LIGHT_2 && mComboQueued) {
            startAttack(PLAYER_LIGHT_3);
        } else {
            mPlayerAction = PLAYER_FREE;
            mGameState.player->setAnimationAtlas(mIdleAnimation);
            mGameState.player->setFrameSpeed(IDLE_FRAME_SPEED);
            mPlayerIsRunning = false;
        }
    }
}

void Level::setEnemyAnimation(int i)
{
    int type = mEnemyType[i];

    switch (mEnemies[i]->getAIState()) {
    case FOLLOWING: mEnemies[i]->setAnimationAtlas(mEnemyWalk[type]); break;
    case WINDUP: mEnemies[i]->setAnimationAtlas(mEnemyWindup[type]); break;
    case ATTACKING: mEnemies[i]->setAnimationAtlas(mEnemyAttack[type]); break;
    case RECOVERING: mEnemies[i]->setAnimationAtlas(mEnemyRecover[type]); break;
    case HURT: mEnemies[i]->setAnimationAtlas(mEnemyHurt[type]); break;
    case DYING: mEnemies[i]->setAnimationAtlas(mEnemyDeath[type]); break;
    case IDLE: mEnemies[i]->setAnimationAtlas(mEnemySpawn[type]); break;
    default: mEnemies[i]->setAnimationAtlas(mEnemyIdle[type]); break;
    }
}

void Level::updateEnemies(float deltaTime)
{
    for (int i = 0; i < ENEMY_COUNT; i++) {
        if (!mEnemies[i]->isActive()) continue;

        // the rock monster is able to walk over rocks
        Map *map = mGameState.map;
        if (mEnemyType[i] == ENEMY_ROCK) map = nullptr;

        mEnemies[i]->update(
            deltaTime,         // delta time / fixed timestep
            mGameState.player, // player, so the AI can chase player
            map,               // map (none for the rock beast)
            nullptr,           // collidable entities
            0                  // col. entity count
        );

        // the AI switched to something new play the matcing animation
        AIState state = mEnemies[i]->getAIState();

        if (state != mEnemyLastState[i]) {
            setEnemyAnimation(i);

            if (state == WINDUP) {
                PlaySound(mWarningSound);
                mEnemyStrikeDone[i] = false;
            }

            if (state == ATTACKING && mEnemyType[i] == ENEMY_ZAPPER) {
                fireBolt(i);
                mEnemyStrikeDone[i] = true;
            }

            mEnemyLastState[i] = state;
        }

        if (state == ATTACKING && !mEnemyStrikeDone[i]) {
            float facing = 1.0f;
            if (mEnemies[i]->getDirection() == LEFT) facing = -1.0f;

            mEnemyHitbox->setPosition({
                mEnemies[i]->getPosition().x + facing * Entity::CRAWL_ATTACK_RANGE / 2.0f,
                mEnemies[i]->getPosition().y
            });
            bool hits = mEnemyHitbox->isColliding(mGameState.player);

            if (hits && mShieldBubble->isActive()) {
                mEnemyStrikeDone[i] = true;
                parryEnemy(i);
            } else if (hits && !mGameState.player->isFlashing()) {
                mEnemyStrikeDone[i] = true;
                hurtPlayer(ENEMY_INFO[mEnemyType[i]].damage);

                if (mPlayerAction == PLAYER_DEAD) return;
            }
        }
    }

    // collision for enemies so they dont go in each other
    for (int i = 0; i < ENEMY_COUNT; i++) {
        for (int j = i + 1; j < ENEMY_COUNT; j++) {
            if (!mEnemies[i]->isActive() || !mEnemies[i]->isColliding(mEnemies[j])) continue;

            Vector2 apart = Vector2Subtract(mEnemies[i]->getPosition(), mEnemies[j]->getPosition());
            if (GetLength(apart) == 0.0f) apart = { 1.0f, 0.0f };
            Normalise(&apart);

            Vector2 newI = Vector2Add(mEnemies[i]->getPosition(), Vector2Scale(apart, 2.0f));
            Vector2 newJ = Vector2Subtract(mEnemies[j]->getPosition(), Vector2Scale(apart, 2.0f));

            if (isClearSpot(mEnemies[i], newI)) mEnemies[i]->setPosition(newI);
            if (isClearSpot(mEnemies[j], newJ)) mEnemies[j]->setPosition(newJ);
        }
    }
}

void Level::checkSwordHits()
{
    if (!mSwordHitbox->isActive()) return;

    for (int i = 0; i < ENEMY_COUNT; i++) {
        Entity *enemy = mEnemies[i];

        if (!enemy->isActive() || enemy->getAIState() == DYING) continue;
        if (mEnemyHitBySwing[i] == mSwingNumber) continue;
        if (!mSwordHitbox->isColliding(enemy)) continue;

        mEnemyHitBySwing[i] = mSwingNumber;

        if (ENEMY_INFO[mEnemyType[i]].armored && mPlayerAction != PLAYER_HEAVY) {
            playEffect(mClangSpark, mSwordHitbox->getPosition(), &mClangTimer, CLANG_TIME);
            PlaySound(mClangSound);
            continue;
        }

        damageEnemy(i, swordDamage(enemy), mPlayerAction == PLAYER_HEAVY);
        siphonHeal();
    }
}

void Level::startParry()
{
    mPlayerAction = PLAYER_PARRY;
    mParryTimer = 0.0f;
    mComboQueued = false;
    mAttackDirection = mGameState.player->getDirection();
    mSwordHitbox->deactivate();

    mGameState.player->setAnimationAtlas(mGuardAnimation);
    mPlayerIsRunning = false;

    mShieldBubble->activate();
    mShieldBubble->resetAnimation();
    PlaySound(mShieldUpSound);
}

// after parry
void Level::updateParry(float deltaTime)
{
    mParryTimer += deltaTime;
    if (mShieldBubble->isActive() && mParryTimer >= mParryWindow) {
        mShieldBubble->deactivate();

        mShieldBreak->activate();
        mShieldBreak->resetAnimation();
        mShieldBreakTimer = SHIELD_BREAK_TIME;

        mParryCooldown = PARRY_COOLDOWN;
        PlaySound(mShieldBreakSound);
    }

    if (mParryTimer >= PARRY_LOCK_TIME && mParryTimer >= mParryWindow) {
        mPlayerAction = PLAYER_FREE;
        mGameState.player->setAnimationAtlas(mIdleAnimation);
        mGameState.player->setFrameSpeed(IDLE_FRAME_SPEED);
        mPlayerIsRunning = false;
    }
}

void Level::parryEnemy(int i)
{
    mEnemies[i]->setAIState(STUNNED);
    mEnemies[i]->setAITimer(STUN_TIME);
    mEnemies[i]->resetMovement();

    goodParry({
        (mGameState.player->getPosition().x + mEnemies[i]->getPosition().x) / 2.0f,
        mGameState.player->getPosition().y
    });
}

void Level::updateEffects(float deltaTime)
{
    Vector2 shieldPosition = {
        mGameState.player->getPosition().x,
        mGameState.player->getPosition().y + SHIELD_OFFSET_Y
    };

    mShieldBubble->setPosition(shieldPosition);
    mShieldBreak->setPosition(shieldPosition);
    mShieldBubble->update(deltaTime, nullptr, nullptr, nullptr, 0);
    mShieldBreak->update(deltaTime, nullptr, nullptr, nullptr, 0);
    mParrySpark->update(deltaTime, nullptr, nullptr, nullptr, 0);
    mStunStars->update(deltaTime, nullptr, nullptr, nullptr, 0);

    if (mShieldBreakTimer > 0.0f) {
        mShieldBreakTimer -= deltaTime;
        if (mShieldBreakTimer <= 0.0f) mShieldBreak->deactivate();
    }

    if (mParrySparkTimer > 0.0f) {
        mParrySparkTimer -= deltaTime;
        if (mParrySparkTimer <= 0.0f) mParrySpark->deactivate();
    }

    mSpawnBeam->update(deltaTime, nullptr, nullptr, nullptr, 0);
    updateOnce(mBoltBurst, &mBoltBurstTimer, deltaTime);
    updateOnce(mDashDust, &mDashDustTimer, deltaTime);
    mAmbient->update(deltaTime, nullptr, nullptr, nullptr, 0);
    updateOnce(mClangSpark, &mClangTimer, deltaTime);
    updateOnce(mNovaBlast, &mNovaTimer, deltaTime);
    for (int i = 0; i < STORM_TARGETS; i++) updateOnce(mStormStrikes[i], &mStormTimers[i], deltaTime);
    mChargeAura->setPosition(mGameState.player->getPosition());
    mChargeAura->update(deltaTime, nullptr, nullptr, nullptr, 0);
    updateOnce(mBeaconPulse, &mBeaconPulseTimer, deltaTime);
    updateOnce(mBossExplosion, &mBossExplosionTimer, deltaTime);
    updateOnce(mSlamWave, &mSlamWaveTimer, deltaTime);
    mExitAura->update(deltaTime, nullptr, nullptr, nullptr, 0);

    if (mSpawnBeamTimer > 0.0f) {
        mSpawnBeamTimer -= deltaTime;
        if (mSpawnBeamTimer <= 0.0f) mSpawnBeam->deactivate();
    }
}

// health becomes 0!
void Level::killPlayer()
{
    mPlayerAction = PLAYER_DEAD;
    mDeathTimer = 0.0f;
    mParryCooldown = 0.0f;
    mAttackDirection = mGameState.player->getDirection();

    mSwordHitbox->deactivate();
    mShieldBubble->deactivate();

    mGameState.player->startFlashing(0.0f);
    mGameState.player->setAnimationAtlas(mDeathAnimation);
    mGameState.player->setFrameSpeed(DEATH_FRAME_SPEED);

    PlaySound(mPlayerDeathSound);
}

void Level::updateDeath(float deltaTime)
{
    mDeathTimer += deltaTime;
    mGameState.player->resetMovement();
    mGameState.player->setDirection(mAttackDirection);

    if (mDeathTimer >= DEATH_ANIMATION_TIME) mGameState.player->setAnimationAtlas(mDeadAnimation);
    mGameState.player->update(deltaTime, nullptr, mGameState.map, nullptr, 0);
    if (mDeathTimer >= LOSE_SCREEN_DELAY) mGameState.nextSceneID = LOSE;
}

void Level::spawnEnemy(int type)
{
    for (int i = 0; i < ENEMY_COUNT; i++) {
        if (mEnemyType[i] != type) continue;
        if (mEnemies[i]->isActive()) continue;

        // random spawn point
        int spot = GetRandomValue(0, SPAWN_POINT_COUNT - 1);
        Vector2 position = { 0.0f, 0.0f };

        for (int tries = 0; tries < SPAWN_POINT_COUNT; tries++) {
            position = { SPAWN_POINTS[spot].x * TILE_DIMENSION, SPAWN_POINTS[spot].y * TILE_DIMENSION };

            if (Vector2Distance(position, mGameState.player->getPosition()) >= SAFE_SPAWN_DISTANCE &&
                isClearSpot(mEnemies[i], position)) break;

            spot = (spot + 1) % SPAWN_POINT_COUNT;
        }

        // harder waves
        EnemyInfo info = ENEMY_INFO[type];
        int level = mGameState.difficulty - 1;

        mEnemies[i]->setPosition(position);
        mEnemies[i]->setHealth(info.health + level * HEALTH_PER_DIFFICULTY);
        mEnemies[i]->setSpeed(info.speed + mWave * CRAWLER_SPEED_PER_WAVE + level * SPEED_PER_DIFFICULTY);
        mEnemies[i]->resetMovement();
        mEnemies[i]->setAIState(FOLLOWING);
        mEnemies[i]->setAITimer(0.0f);

        if (info.spawnTime > 0.0f) {
            mEnemies[i]->setAIState(IDLE);
            mEnemies[i]->setAITimer(info.spawnTime);
        }

        setEnemyAnimation(i);
        mEnemies[i]->startFlashing(SPAWN_FLASH_TIME);
        mEnemies[i]->activate();

        mEnemyLastState[i] = mEnemies[i]->getAIState();
        mEnemyStrikeDone[i] = false;
        mEnemyHitBySwing[i] = -1;

        // the teleport beam shows where it arrived
        mSpawnBeam->setPosition({ position.x, position.y + BEAM_OFFSET_Y });
        mSpawnBeam->activate();
        mSpawnBeam->resetAnimation();
        mSpawnBeamTimer = BEAM_TIME;
        PlaySound(mSpawnSound);

        return;
    }
}

// a pause before wave and then send a wave one crawler at a time wait until it's cleared repeat
void Level::updateWaves(float deltaTime)
{
    if (!mWaveRunning)
    {
        mWaveBreakTimer -= deltaTime;
        if (mWaveBreakTimer > 0.0f) return;

        if (mWave >= WAVE_COUNT) {
            callBoss();
            return;
        }

        mWaveRunning = true;
        mEnemiesToSpawn = 0;
        for (int type = 0; type < ENEMY_TYPE_COUNT; type++) {
            mToSpawn[type] = mStage->waveMix[mWave][type];
            mEnemiesToSpawn += mToSpawn[type];
        }
        mSpawnTimer = 0.0f;
        return;
    }

    // the enemies of this wave arrive one at a time, in a random order
    if (mEnemiesToSpawn > 0)
    {
        mSpawnTimer -= deltaTime;

        // spawn only a small number not all to the intended wave
        int alive = 0;
        for (int i = 0; i < ENEMY_COUNT; i++) {
            if (mEnemies[i]->isActive()) alive++;
        }

        if (mSpawnTimer <= 0.0f && alive < MAX_ALIVE) {
            int type = GetRandomValue(0, ENEMY_TYPE_COUNT - 1);
            while (mToSpawn[type] == 0) type = (type + 1) % ENEMY_TYPE_COUNT;

            spawnEnemy(type);
            mToSpawn[type]--;
            mEnemiesToSpawn--;
            mSpawnTimer = SPAWN_INTERVAL;
        }
        return;
    }

    // all of them arived the wave is cleared once no enemy left
    for (int i = 0; i < ENEMY_COUNT; i++) {
        if (mEnemies[i]->isActive()) return;
    }

    mWaveRunning = false;
    mWave++;
    mGameState.wavesCleared = mWave;
    mWaveBreakTimer = WAVE_BREAK_TIME;
    PlaySound(mWaveClearSound);

    // a little repair for clearing the wave
    mGameState.playerHealth += WAVE_HEAL;
    if (mGameState.playerHealth > mGameState.playerMaxHealth)
        mGameState.playerHealth = mGameState.playerMaxHealth;

    // every wave you beat gives you an upgrade
    startUpgradePick();
}

bool Level::isClearSpot(Entity *entity, Vector2 position)
{
    float halfWidth = entity->getColliderDimensions().x / 2.0f;
    float halfHeight = entity->getColliderDimensions().y / 2.0f;
    float xOverlap = 0.0f;
    float yOverlap = 0.0f;

    if (mGameState.map->isSolidTileAt({ position.x - halfWidth, position.y - halfHeight }, &xOverlap, &yOverlap)) return false;
    if (mGameState.map->isSolidTileAt({ position.x + halfWidth, position.y - halfHeight }, &xOverlap, &yOverlap)) return false;
    if (mGameState.map->isSolidTileAt({ position.x - halfWidth, position.y + halfHeight }, &xOverlap, &yOverlap)) return false;
    if (mGameState.map->isSolidTileAt({ position.x + halfWidth, position.y + halfHeight }, &xOverlap, &yOverlap)) return false;

    return true;
}

void Level::hurtPlayer(int damage)
{
    if (mPlayerAction == PLAYER_DEAD) return; // already dead
    mGameState.playerHealth -= damage;

    // out of health: the droid dies
    if (mGameState.playerHealth <= 0) {
        mGameState.playerHealth = 0;
        killPlayer();
        return;
    }

    mGameState.player->startFlashing(PLAYER_HURT_FLASH);
    PlaySound(mPlayerHurtSound);
}

int Level::swordDamage(Entity *enemy)
{
    int damage = LIGHT_DAMAGE;
    if (mPlayerAction == PLAYER_LIGHT_3) damage = LIGHT_3_DAMAGE;
    if (mPlayerAction == PLAYER_HEAVY) damage = HEAVY_DAMAGE;

    // a fully charged heavy hits twice as hard
    if (mPlayerAction == PLAYER_HEAVY && mChargedSwing)
        damage = static_cast<int>(damage * CHARGE_MULTIPLIER);

    // a counter attack a parried emmemy has more damage dealt which is 3x
    if (mPlayerAction == PLAYER_HEAVY && enemy->getAIState() == STUNNED)
        damage *= STUN_DAMAGE_MULTIPLIER;

    return static_cast<int>(damage * mDamageMultiplier);
}

void Level::goodParry(Vector2 sparkPosition)
{
    mGameState.parryCount++;
    mParrySpark->setPosition(sparkPosition);
    mParrySpark->activate();
    mParrySpark->resetAnimation();
    mParrySparkTimer = PARRY_SPARK_TIME;
    PlaySound(mParrySound);

    // good parry has no cooldown
    mShieldBubble->deactivate();
    mPlayerAction = PLAYER_FREE;
    mGameState.player->setAnimationAtlas(mIdleAnimation);
    mGameState.player->setFrameSpeed(IDLE_FRAME_SPEED);
    mPlayerIsRunning = false;
}

void Level::callBoss()
{
    mStagePhase = PHASE_BOSS_CALLED;
    mBossTimer  = BOSS_ARRIVE_DELAY;

    playEffect(mBeaconPulse, mPod->getPosition(), &mBeaconPulseTimer, PULSE_TIME);
    PlaySound(mBeaconSound);
}

void Level::spawnBoss()
{
    Vector2 position = { 19.0f * TILE_DIMENSION, 7.5f * TILE_DIMENSION };
    if (mGameState.player->getPosition().x > LEVEL_WIDTH * TILE_DIMENSION / 2.0f)
        position = { 7.0f * TILE_DIMENSION, 7.5f * TILE_DIMENSION };

    mBoss->setPosition(position);
    mBoss->setHealth(mStage->boss.health);
    mBoss->setAIState(FOLLOWING);
    mBoss->setAITimer(Entity::BOSS_MOVE_TIME);
    mBoss->setAnimationAtlas(mStage->bossWalk);
    mBoss->startFlashing(SPAWN_FLASH_TIME);
    mBoss->activate();
    mBossLastState = FOLLOWING;

    mSpawnBeam->setPosition({ position.x, position.y + BEAM_OFFSET_Y });
    mSpawnBeam->activate();
    mSpawnBeam->resetAnimation();
    mSpawnBeamTimer = BEAM_TIME;
    PlaySound(mSpawnSound);

    StopMusicStream(mGameState.bgm);
    UnloadMusicStream(mGameState.bgm);
    mGameState.bgm = LoadMusicStream("assets/game/music/boss.ogg");
    SetMusicVolume(mGameState.bgm, LEVEL_MUSIC_VOLUME);
    PlayMusicStream(mGameState.bgm);

    mStagePhase = PHASE_BOSS;
}

void Level::updateBoss(float deltaTime)
{
    if (mStagePhase == PHASE_BOSS_CALLED) {
        mBossTimer -= deltaTime;
        if (mBossTimer <= 0.0f) spawnBoss();
        return;
    }

    if (mStagePhase == PHASE_EXIT) {
        if (Vector2Distance(mGameState.player->getPosition(), mPod->getPosition()) < POD_EXIT_DISTANCE) {
            saveRun();
            mGameState.nextSceneID = mNextScene;
        }
        return;
    }

    mBoss->update(
        deltaTime,         // delta time / fixed timestep
        mGameState.player, // player, so the AI can follow droid
        mGameState.map,    // map
        nullptr,           // collidable entities
        0                  // col. entity count
    );

    AIState state = mBoss->getAIState();

    if (state != mBossLastState) {
        if (state == ATTACKING && mBossSlamming)
        {
            bossSlam();
            state = mBoss->getAIState();
        }

        setBossAnimation();

        if (state == WINDUP) {
            PlaySound(mWarningSound);
            mBossSlamming = Vector2Distance(mGameState.player->getPosition(), mBoss->getPosition()) <
                            Entity::BOSS_SLAM_RANGE;
        }

        // boss half health shoots more
        if (state == ATTACKING) {
            mShotsLeft = BOSS_SHOTS;
            if (mBoss->getHealth() <= mStage->boss.health / 2) mShotsLeft = BOSS_ANGRY_SHOTS;
            mShotTimer = 0.0f;
        }

        mBossLastState = state;
    }

    if (state == ATTACKING) {
        mShotTimer -= deltaTime;

        if (mShotTimer <= 0.0f && mShotsLeft > 0) {
            fireBolt(-1); // -1 = the boss is shooting
            mShotsLeft--;
            mShotTimer = BOLT_INTERVAL;
        } else if (mShotTimer <= 0.0f && mShotsLeft == 0) {
            mBoss->setAIState(RECOVERING);
            mBoss->setAITimer(Entity::BOSS_RECOVER_TIME);
        }
    }

    if (!mBossCalledHelp && mBoss->isActive() && mBoss->getHealth() <= mStage->boss.health / 2) {
        spawnEnemy(ENEMY_CRAWLER);
        spawnEnemy(ENEMY_CRAWLER);
        mBossCalledHelp = true;
    }

    mGameState.bossHealth = mBoss->getHealth();

    if (!mBoss->isActive()) {
        mStagePhase = PHASE_EXIT;
        mGameState.bossHealth = 0;

        mExitAura->setPosition({ mPod->getPosition().x, mPod->getPosition().y + AURA_OFFSET_Y });
        mExitAura->activate();
        PlaySound(mPodOpenSound);
    }
}

// picks the boss animation that matches what its AI is doing
void Level::setBossAnimation()
{
    switch (mBoss->getAIState()) {
    case FOLLOWING: mBoss->setAnimationAtlas(mStage->bossWalk); break;
    case WINDUP: mBoss->setAnimationAtlas(mStage->bossPrep); break;
    case ATTACKING: mBoss->setAnimationAtlas(mStage->bossShoot); break;
    case DYING: mBoss->setAnimationAtlas(mStage->bossDeath); break;
    default: mBoss->setAnimationAtlas(mStage->bossIdle); break;
    }
}

// fires one ball of lightning at where the droid is right now from the boss gun or a zappes eye
void Level::fireBolt(int owner)
{
    Entity *shooter = mBoss;
    Vector2 gun = mStage->boss.muzzle;

    if (owner >= 0) {
        shooter = mEnemies[owner];
        gun = { ZAPPER_MUZZLE_X, ZAPPER_MUZZLE_Y };
    }

    for (int i = 0; i < BOLT_COUNT; i++) {
        if (mBolts[i]->isActive()) continue;

        float facing = 1.0f;
        if (shooter->getDirection() == LEFT) facing = -1.0f;

        Vector2 muzzle = {
            shooter->getPosition().x + facing * gun.x,
            shooter->getPosition().y + gun.y
        };

        Vector2 aim = Vector2Subtract(mGameState.player->getPosition(), muzzle);
        if (GetLength(aim) > 0.0f) Normalise(&aim);
        else aim = { facing, 0.0f };

        mBolts[i]->setPosition(muzzle);
        mBolts[i]->setMovement(aim);
        mBolts[i]->activate();
        mBoltReflected[i] = false;
        mBoltOwner[i]     = owner;

        PlaySound(mBossShotSound);
        return;
    }
}

// moves the shots and cheks what they hit walls the droid or its shield, or whoever fired a reflected one
void Level::updateBolts(float deltaTime)
{
    for (int i = 0; i < BOLT_COUNT; i++) {
        Entity *bolt = mBolts[i];
        if (!bolt->isActive()) continue;

        // no map here, so it flies straight through the air
        bolt->update(deltaTime, nullptr, nullptr, nullptr, 0);

        float xOverlap = 0.0f;
        float yOverlap = 0.0f;

        // hit a wall or a rock burst
        if (mGameState.map->isSolidTileAt(bolt->getPosition(), &xOverlap, &yOverlap)) {
            playEffect(mBoltBurst, bolt->getPosition(), &mBoltBurstTimer, BOLT_BURST_TIME);
            bolt->deactivate();
            continue;
        }

        // a shot coming at the droid
        if (!mBoltReflected[i] && bolt->isColliding(mGameState.player)) {
            if (mShieldBubble->isActive()) {
                Entity *shooter = mBoss;
                if (mBoltOwner[i] >= 0) shooter = mEnemies[mBoltOwner[i]];

                Vector2 back = Vector2Subtract(shooter->getPosition(), bolt->getPosition());
                if (GetLength(back) > 0.0f) Normalise(&back);

                bolt->setMovement(back);
                mBoltReflected[i] = true;
                goodParry(bolt->getPosition());
            } else if (!mGameState.player->isFlashing()) {
                playEffect(mBoltBurst, bolt->getPosition(), &mBoltBurstTimer, BOLT_BURST_TIME);
                bolt->deactivate();
                int damage = BOLT_DAMAGE;
                if (mBoltOwner[i] >= 0) damage = ENEMY_INFO[ENEMY_ZAPPER].damage;
                hurtPlayer(damage);
            }
            continue;
        }

        if (mBoltReflected[i] && mBoltOwner[i] >= 0) {
            int owner = mBoltOwner[i];
            Entity *shooter = mEnemies[owner];

            if (shooter->isActive() && shooter->getAIState() != DYING && bolt->isColliding(shooter)) {
                playEffect(mBoltBurst, bolt->getPosition(), &mBoltBurstTimer, BOLT_BURST_TIME);
                bolt->deactivate();
                damageEnemy(owner, REFLECT_DAMAGE, false);
            }
            continue;
        }

        if (mBoltReflected[i] && mBoss->getAIState() != DYING && bolt->isColliding(mBoss)) {
            playEffect(mBoltBurst, bolt->getPosition(), &mBoltBurstTimer, BOLT_BURST_TIME);
            bolt->deactivate();
            damageBoss(REFLECT_DAMAGE);

            if (mBoss->getAIState() != DYING) {
                mBoss->setAIState(STUNNED);
                mBoss->setAITimer(BOSS_STUN_TIME);
            }
        }
    }
}

void Level::damageBoss(int damage)
{
    mBoss->setHealth(mBoss->getHealth() - damage);
    mBoss->startFlashing(CRAWLER_HURT_FLASH);
    PlaySound(mBossHitSound);

    if (mBoss->getHealth() <= 0) {
        mBoss->setHealth(0);
        mBoss->setAIState(DYING);
        mBoss->setAITimer(mStage->boss.deathTime);
        mBoss->resetMovement();

        playEffect(mBossExplosion, mBoss->getPosition(), &mBossExplosionTimer, EXPLOSION_TIME);
        PlaySound(mBossDeathSound);
    }
}

// the sword hits the boss once per swing there should be no knockback as boss is big
void Level::checkBossHits()
{
    if (!mSwordHitbox->isActive() || !mBoss->isActive()) return;
    if (mBoss->getAIState() == DYING || mBossHitBySwing == mSwingNumber) return;
    if (!mSwordHitbox->isColliding(mBoss)) return;

    mBossHitBySwing = mSwingNumber;
    damageBoss(swordDamage(mBoss));
    siphonHeal();
}

// makes a switched-off effect sprite (cellSize = one frame of the png, in pixels)
Entity *Level::makeEffect(const char *textureFilepath, Vector2 cellSize, float scale,
                           Vector2 sheetDimensions, std::map<Direction, std::vector<int>> animation,
                           int frameSpeed)
{
    Entity *effect = new Entity(
        { 0.0f, 0.0f },                                  // position (set when it plays)
        { cellSize.x * scale, cellSize.y * scale },      // scale
        textureFilepath,                                 // texture file address
        ATLAS,                                           // single image or atlas?
        sheetDimensions,                                 // atlas dimensions (rows, cols)
        animation,                                       // actual atlas
        NONE                                             // entity type
    );

    effect->setFrameSpeed(frameSpeed);
    effect->deactivate();
    return effect;
}

void Level::playEffect(Entity *effect, Vector2 position, float *timer, float duration)
{
    effect->setPosition(position);
    effect->activate();
    effect->resetAnimation();
    *timer = duration;
}

void Level::updateOnce(Entity *effect, float *timer, float deltaTime)
{
    effect->update(deltaTime, nullptr, nullptr, nullptr, 0);

    if (*timer > 0.0f) {
        *timer -= deltaTime;
        if (*timer <= 0.0f) effect->deactivate();
    }
}

void Level::startDash()
{
    mDashDirection = mGameState.player->getMovement();

    if (GetLength(mDashDirection) == 0.0f) {
        mDashDirection = { 1.0f, 0.0f };
        if (mGameState.player->getDirection() == LEFT) mDashDirection = { -1.0f, 0.0f };
    }
    Normalise(&mDashDirection);

    mPlayerAction = PLAYER_DASH;
    mDashTimer = DASH_TIME;
    mAttackDirection = mGameState.player->getDirection();

    mGameState.player->setSpeed(DASH_SPEED);
    mGameState.player->setAnimationAtlas(mRunAnimation);
    mGameState.player->setFrameSpeed(RUN_FRAME_SPEED);
    mGameState.player->startFlashing(DASH_TIME);
    mPlayerIsRunning = true;

    playEffect(mDashDust,
               { mGameState.player->getPosition().x, mGameState.player->getPosition().y + DUST_OFFSET_Y },
               &mDashDustTimer, DUST_TIME);
    PlaySound(mDashSound);
}

void Level::updateDash(float deltaTime)
{
    mDashTimer -= deltaTime;
    if (mDashTimer > 0.0f) return;

    mPlayerAction = PLAYER_FREE;
    mGameState.player->setSpeed(mPlayerSpeed);

    mAbilityCooldown = ABILITIES[ABILITY_DASH].cooldown * mCooldownFactor;
    mAbilityCooldownFull = mAbilityCooldown;
}

void Level::startUpgradePick()
{
    for (int i = 0; i < CARD_COUNT; i++)
    {
        int pick = GetRandomValue(0, UPGRADE_COUNT - 1);
        bool taken = true;
        while (taken) {
            taken = false;
            for (int j = 0; j < i; j++) {
                if (mCardChoices[j] == pick) taken = true;
            }
            if (pick == UPGRADE_DASH + mAbility) taken = true;
            if (taken) pick = (pick + 1) % UPGRADE_COUNT;
        }
        mCardChoices[i] = pick;
    }

    mPickingUpgrade = true;
    mCardSelected = 1;
    mCardTimer = 0.0f;

    // keys that are already held down don't count as new presses
    mLeftKeyWasDown = IsKeyDown(KEY_A);
    mRightKeyWasDown = IsKeyDown(KEY_D);
    mConfirmKeyWasDown = IsKeyDown(KEY_J) || IsKeyDown(KEY_ENTER);
}

void Level::updateUpgradePick(float deltaTime)
{
    mCardTimer += deltaTime;

    bool leftDown = IsKeyDown(KEY_A);
    bool rightDown = IsKeyDown(KEY_D);
    bool confirmDown = IsKeyDown(KEY_J) || IsKeyDown(KEY_ENTER);

    bool leftPressed = leftDown && !mLeftKeyWasDown;
    bool rightPressed = rightDown && !mRightKeyWasDown;
    bool confirmPressed = confirmDown && !mConfirmKeyWasDown;

    mLeftKeyWasDown = leftDown;
    mRightKeyWasDown = rightDown;
    mConfirmKeyWasDown = confirmDown;

    if (mCardTimer < CARD_INPUT_DELAY) return;

    if (leftPressed && mCardSelected > 0) {
        mCardSelected--;
        PlaySound(mCardMoveSound);
    } else if (rightPressed && mCardSelected < CARD_COUNT - 1) {
        mCardSelected++;
        PlaySound(mCardMoveSound);
    }

    if (confirmPressed) {
        applyUpgrade(mCardChoices[mCardSelected]);
        PlaySound(mWaveClearSound);
        mPickingUpgrade = false;
        mLightKeyWasDown = true;
    }
}

void Level::applyUpgrade(int upgrade)
{
    switch (upgrade)
    {
    case UPGRADE_REPAIR:
        mGameState.playerHealth += REPAIR_AMOUNT;
        if (mGameState.playerHealth > mGameState.playerMaxHealth) {
            mGameState.playerHealth = mGameState.playerMaxHealth; }
        break;

    case UPGRADE_PLATING:
        mGameState.playerMaxHealth += PLATING_AMOUNT;
        mGameState.playerHealth    += PLATING_AMOUNT;
        break;

    case UPGRADE_BLADE:
        mDamageMultiplier += BLADE_BONUS;
        break;

    case UPGRADE_SERVOS:
        mPlayerSpeed += SERVOS_BONUS;
        mGameState.player->setSpeed(mPlayerSpeed);
        break;

    case UPGRADE_SHIELD:
        mParryWindow += SHIELD_BONUS;
        break;

    case UPGRADE_THRUSTERS:
        mCooldownFactor *= THRUSTERS_FACTOR;
        break;

    case UPGRADE_SIPHON:
        mSiphonAmount += SIPHON_AMOUNT;
        break;

    case UPGRADE_QUICK_CHARGE:
        mChargeTime *= QUICK_CHARGE_FACTOR;
        break;

    case UPGRADE_DASH:

    case UPGRADE_STORM:

    case UPGRADE_NOVA:
        mAbility = upgrade - UPGRADE_DASH;
        mAbilityCooldown = 0.0f;
        break;

    default:
        break;
    }
}

void Level::drawCentredText(const char *text, float centreX, float y, int size, Color colour)
{
    int width = MeasureText(text, size);
    DrawText(text, static_cast<int>(centreX) - width / 2, static_cast<int>(y), size, colour);
}

void Level::renderUI()
{
    if (mBannerTimer > 0.0f) {
        float fade = mBannerTimer;
        if (fade > 1.0f) fade = 1.0f;

        drawCentredText(mStage->name, mOrigin.x, 110.0f, 40, Fade(WHITE, fade));
        drawCentredText("Clear the waves. The beacon will call the boss.", mOrigin.x, 160.0f, 20, Fade(LIGHTGRAY, fade));
    }

    if (!mPickingUpgrade) return;

    float screenWidth = mOrigin.x * 2.0f;
    float screenHeight = mOrigin.y * 2.0f;

    DrawRectangle(0, 0, static_cast<int>(screenWidth), static_cast<int>(screenHeight), Fade(BLACK, 0.6f));
    drawCentredText("CHOOSE AN UPGRADE", mOrigin.x, 65.0f, 36, WHITE);

    float cardWidth = mCardTexture.width  * CARD_SCALE;
    float cardHeight = mCardTexture.height * CARD_SCALE;
    float rowWidth = CARD_COUNT * cardWidth + (CARD_COUNT - 1) * CARD_SPACING;
    float rowLeft = mOrigin.x - rowWidth / 2.0f;

    for (int i = 0; i < CARD_COUNT; i++) {
        Upgrade upgrade = UPGRADES[mCardChoices[i]];

        float cardX   = rowLeft + i * (cardWidth + CARD_SPACING);
        float cardY   = CARD_TOP;
        float centreX = cardX + cardWidth / 2.0f;

        Color tint = GRAY;
        if (i == mCardSelected) {
            cardY -= CARD_LIFT;
            tint = WHITE;
        }

        Texture2D frame = mCardTexture;
        if (mCardChoices[i] >= UPGRADE_DASH) frame = mAbilityCardTexture;

        DrawTexturePro(
            frame,
            { 0.0f, 0.0f, static_cast<float>(frame.width), static_cast<float>(frame.height) },
            { cardX, cardY, cardWidth, cardHeight },
            { 0.0f, 0.0f }, 0.0f, tint
        );

        DrawTexturePro(
            mIconTexture,
            getUVRectangle(&mIconTexture, upgrade.icon, ICON_ROWS, ICON_COLS),
            { centreX - ICON_SIZE / 2.0f, cardY + 60.0f, ICON_SIZE, ICON_SIZE },
            { 0.0f, 0.0f }, 0.0f, tint
        );

        drawCentredText(upgrade.name,  centreX, cardY + 185.0f, 20, tint);
        drawCentredText(upgrade.line1, centreX, cardY + 225.0f, 18, tint);
        drawCentredText(upgrade.line2, centreX, cardY + 250.0f, 18, tint);
    }

    drawCentredText("A / D to choose     J or ENTER to take it", mOrigin.x, screenHeight - 50.0f, 20, LIGHTGRAY);
}

void Level::bossSlam()
{
    playEffect(mSlamWave, { mBoss->getPosition().x, mBoss->getPosition().y + SLAM_OFFSET_Y },
               &mSlamWaveTimer, SLAM_WAVE_TIME);
    PlaySound(mSlamSound);

    bool inRange = Vector2Distance(mGameState.player->getPosition(), mBoss->getPosition()) <
                   Entity::BOSS_SLAM_RANGE;

    if (inRange && mShieldBubble->isActive()) {
        goodParry({
            (mGameState.player->getPosition().x + mBoss->getPosition().x) / 2.0f,
            mGameState.player->getPosition().y
        });
        mBoss->setAIState(STUNNED);
        mBoss->setAITimer(BOSS_STUN_TIME);
        return;
    }

    if (inRange && !mGameState.player->isFlashing()) hurtPlayer(SLAM_DAMAGE);
    mBoss->setAIState(RECOVERING);
    mBoss->setAITimer(Entity::BOSS_RECOVER_TIME);
}

void Level::startCharging()
{
    mPlayerAction = PLAYER_CHARGING;
    mChargeTimer = 0.0f;
    mChargeReady = false;
    mAttackDirection = mGameState.player->getDirection();

    mGameState.player->setAnimationAtlas(mChargeAnimation);
    mPlayerIsRunning = false;
}

void Level::updateCharging(float deltaTime)
{
    mChargeTimer += deltaTime;
    // just reached full charge
    if (!mChargeReady && mChargeTimer >= mChargeTime) {
        mChargeReady = true;
        PlaySound(mChargeReadySound);
    }

    if (!IsKeyDown(KEY_I)) {
        startAttack(PLAYER_HEAVY);
        mChargedSwing = mChargeReady;
    }
}

void Level::siphonHeal()
{
    mGameState.playerHealth += mSiphonAmount;

    if (mGameState.playerHealth > mGameState.playerMaxHealth) {
        mGameState.playerHealth = mGameState.playerMaxHealth; }
}

void Level::damageEnemy(int i, int damage, bool knockback)
{
    Entity *enemy = mEnemies[i];

    enemy->setHealth(enemy->getHealth() - damage);
    enemy->startFlashing(CRAWLER_HURT_FLASH);
    PlaySound(mEnemyHitSound);

    if (enemy->getHealth() <= 0) {
        enemy->setAIState(DYING);
        enemy->setAITimer(ENEMY_INFO[mEnemyType[i]].deathTime);
        enemy->resetMovement();
        PlaySound(mEnemyDeathSound);
    } else if (knockback && !ENEMY_INFO[mEnemyType[i]].armored) {
        float push = 1.0f;
        if (enemy->getPosition().x < mGameState.player->getPosition().x) push = -1.0f;

        enemy->setAIState(HURT);
        enemy->setAITimer(KNOCKBACK_TIME);
        enemy->setMovement({ push * KNOCKBACK_POWER, 0.0f });
    }
}

void Level::useAbility()
{
    if (mAbility == ABILITY_DASH)
    {
        startDash();
        return;
    }

    if (mAbility == ABILITY_STORM) castStorm();
    else if (mAbility == ABILITY_NOVA) castNova();

    mAbilityCooldown     = ABILITIES[mAbility].cooldown * mCooldownFactor;
    mAbilityCooldownFull = mAbilityCooldown;
}

void Level::castStorm()
{
    PlaySound(mStormSound);
    int strikes = 0;

    if (mBoss->isActive() && mBoss->getAIState() != DYING &&
        Vector2Distance(mBoss->getPosition(), mGameState.player->getPosition()) < STORM_RANGE) {
        playEffect(mStormStrikes[strikes],
                   { mBoss->getPosition().x, mBoss->getPosition().y + STORM_OFFSET_Y },
                   &mStormTimers[strikes], STORM_TIME);
        damageBoss(STORM_DAMAGE);
        strikes++;
    }

    bool struck[ENEMY_COUNT] = {};

    while (strikes < STORM_TARGETS) {
        int   closest  = -1;
        float shortest = STORM_RANGE;

        for (int i = 0; i < ENEMY_COUNT; i++) {
            if (!mEnemies[i]->isActive() || mEnemies[i]->getAIState() == DYING || struck[i]) continue;

            float distance = Vector2Distance(mEnemies[i]->getPosition(), mGameState.player->getPosition());
            if (distance < shortest) {
                shortest = distance;
                closest  = i;
            }
        }

        if (closest == -1) break;

        struck[closest] = true;
        playEffect(mStormStrikes[strikes],
                   { mEnemies[closest]->getPosition().x, mEnemies[closest]->getPosition().y + STORM_OFFSET_Y },
                   &mStormTimers[strikes], STORM_TIME);
        damageEnemy(closest, STORM_DAMAGE, false);

        if (mEnemies[closest]->getAIState() != DYING) {
            mEnemies[closest]->setAIState(STUNNED);
            mEnemies[closest]->setAITimer(STORM_STUN);
            mEnemies[closest]->resetMovement();
        }
        strikes++;
    }
}

void Level::castNova()
{
    Vector2 centre = mGameState.player->getPosition();

    playEffect(mNovaBlast, { centre.x, centre.y + NOVA_OFFSET_Y }, &mNovaTimer, NOVA_TIME);
    PlaySound(mNovaSound);

    for (int i = 0; i < ENEMY_COUNT; i++) {
        if (!mEnemies[i]->isActive() || mEnemies[i]->getAIState() == DYING) continue;

        if (Vector2Distance(mEnemies[i]->getPosition(), centre) < NOVA_RADIUS) {
            damageEnemy(i, NOVA_DAMAGE, true); }
    }

    if (mBoss->isActive() && mBoss->getAIState() != DYING &&
        Vector2Distance(mBoss->getPosition(), centre) < NOVA_RADIUS) {
        damageBoss(NOVA_DAMAGE);
    }


    for (int i = 0; i < BOLT_COUNT; i++) {
        if (mBolts[i]->isActive() && !mBoltReflected[i] &&
            Vector2Distance(mBolts[i]->getPosition(), centre) < NOVA_RADIUS) {
            mBolts[i]->deactivate(); }
    }
}

void Level::startStage()
{
    mGameState.stage = mStage->number;

    // this stage's music
    mGameState.bgm = LoadMusicStream(mStage->music);
    SetMusicVolume(mGameState.bgm, LEVEL_MUSIC_VOLUME);
    PlayMusicStream(mGameState.bgm);

    mBossLastState  = IDLE;
    mBossHitBySwing = -1;
    mBossCalledHelp = false;
    mGameState.bossHealth = 0;
    mGameState.bossMaxHealth = mStage->boss.health;
    mGameState.bossName = mStage->boss.name;

    mStagePhase = PHASE_WAVES;
    mWave = 0;
    mWaveRunning = false;
    mEnemiesToSpawn = 0;
    mSpawnTimer = 0.0f;
    mWaveBreakTimer = FIRST_WAVE_DELAY;
    mGameState.wavesCleared = 0;

    mGameState.player->setPosition({ 13.0f * TILE_DIMENSION, 9.5f * TILE_DIMENSION });

    if (mStage->number > 0) {
        mGameState.playerHealth += STAGE_HEAL;
        if (mGameState.playerHealth > mGameState.playerMaxHealth)
            mGameState.playerHealth = mGameState.playerMaxHealth;
    }

    mSpawnBeam->setPosition({ mGameState.player->getPosition().x,
                              mGameState.player->getPosition().y + BEAM_OFFSET_Y });
    mSpawnBeam->activate();
    mSpawnBeam->resetAnimation();
    mSpawnBeamTimer = BEAM_TIME;
    PlaySound(mSpawnSound);
    mBannerTimer = BANNER_TIME;
}


// copies the run ino this level at the end of initialise
void Level::loadRun()
{
    mGameState.playerHealth = mRun->health;
    mGameState.playerMaxHealth = mRun->maxHealth;
    mGameState.survivalTime = mRun->survivalTime;
    mDamageMultiplier = mRun->damageMultiplier;
    mPlayerSpeed = mRun->playerSpeed;
    mParryWindow = mRun->parryWindow;
    mCooldownFactor = mRun->cooldownFactor;
    mSiphonAmount = mRun->siphonAmount;
    mChargeTime = mRun->chargeTime;
    mAbility = mRun->ability;
    mGameState.player->setSpeed(mPlayerSpeed);
}

// copies this levels prgress back into the run when the droid reaches the pod
void Level::saveRun()
{
    mRun->health = mGameState.playerHealth;
    mRun->maxHealth = mGameState.playerMaxHealth;
    mRun->survivalTime = mGameState.survivalTime;
    mRun->damageMultiplier = mDamageMultiplier;
    mRun->playerSpeed = mPlayerSpeed;
    mRun->parryWindow = mParryWindow;
    mRun->cooldownFactor = mCooldownFactor;
    mRun->siphonAmount = mSiphonAmount;
    mRun->chargeTime = mChargeTime;
    mRun->ability = mAbility;
}