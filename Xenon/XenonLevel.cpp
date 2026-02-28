#include "XenonLevel.h"

#include "EnemyLoner.h"
#include "EnemyRusher.h"
#include "EnemyDrone.h"

#include "AsteroidStoneBig.h"
#include "AsteroidMetalSmall.h"
#include "AsteroidMetalMedium.h"
#include "AsteroidMetalBig.h"

#include "PowerupPickup.h"

#include "UIScoreHUD.h"

#include "SpaceShip.h"

#include "CollisionLayers.h"

#include <iostream>
#include <algorithm>
#include <cmath>

#include "Random.h"



void XenonLevel::tryDropPickup(float xPixels, float yPixels) //spawn enemy drops
{
    const int roll = GERand::rangeInt(0, 20); //probability of drop
    if (roll != 0)
        return;

    const int pick = GERand::rangeInt(0, 2);
    PowerupPickup::Type t = PowerupPickup::Type::Weapon;
    if (pick == 1)
        t = PowerupPickup::Type::Shield;
    else if (pick == 2)
        t = PowerupPickup::Type::Companion;

    spawnActor<PowerupPickup>(xPixels, yPixels, t);
}


void XenonLevel::onBeginPlay()
{
    // Borders constrain only the player.
    createWorldBounds(32.0f, CollisionLayers::World, CollisionLayers::Player);

    if (getRenderer())
    {
        // background
        setBackground("graphics/galaxy2.bmp", false);

        // paralx background layer
        if (!sideWalls.init(this, "graphics/Blocks.bmp"))
        {
            std::cout << "[XenonLevel] Failed to load Blocks.bmp stone borders. Continuing without them.\n";
        }
        else
        {
            sideWalls.setHorizontal(true);
            sideWalls.setSourceRect(128, 1536, 64, 64);
            sideWalls.setScale(2.0f);
            sideWalls.setSpeed(worldScrollSpeed);
            sideWalls.setEdgeInset(0.0f);
            sideWalls.reset();
        }
    }

    // UI
    hud = spawnActor<UIScoreHUD>(16.0f, 16.0f);
    if (hud)
    {
        hud->setScore(score);
        hud->setHighScore(highScore);

        if (player)
        {
            hud->setLives(player->getLives());
            hud->setHealth(player->getHealth(), player->getMaxHealth());
        }
        else
        {
            hud->setLives(0);
            hud->setHealth(0, 100);
        }
    }
}

void XenonLevel::onUpdate(float deltaTime)
{
    // game over player dead
    if (player && player->isPendingDestroy())
        player = nullptr;

    // Scroll stones
    sideWalls.setSpeed(worldScrollSpeed);
    sideWalls.update(deltaTime);

    //Enemy spawner
    lonerSpawnTimer -= deltaTime;
    rusherSpawnTimer -= deltaTime;
    dronePackTimer -= deltaTime;
    stoneAsteroidTimer -= deltaTime;
    metalAsteroidTimer -= deltaTime;

    // Update UI values
    if (hud)
    {
        hud->setScore(score);
        hud->setHighScore(highScore);

        if (player)
        {
            hud->setLives(player->getLives());
            hud->setHealth(player->getHealth(), player->getMaxHealth());
        }
        else
        {
            hud->setLives(0);
            hud->setHealth(0, 100);
        }
    }

    if (lonerSpawnTimer <= 0.0f)
    {
        if (EnemyLoner::getAliveCount() >= 6)
        {
            lonerSpawnTimer = 0.5f;
        }
        else
        {
        const int h = getViewportHeight();
        const int spanY = std::max(1, h - 160);
        const float y = 80.0f + static_cast<float>(GERand::rangeInt(0, spanY - 1));

        const float x = static_cast<float>(getViewportWidth()) - 160.0f;
        spawnActor<EnemyLoner>(x, y);

        lonerSpawnTimer = 2.5f;
        }
    }

    if (rusherSpawnTimer <= 0.0f)
    {
        const int h = getViewportHeight();
        const int spanY = std::max(1, h - 160);
        const float y = 80.0f + static_cast<float>(GERand::rangeInt(0, spanY - 1));

        const float x = static_cast<float>(getViewportWidth()) + 96.0f;
        spawnActor<EnemyRusher>(x, y);

        rusherSpawnTimer = 1.4f;
    }

    // Drone packs 
    if (dronePackTimer <= 0.0f)
    {
        const int h = getViewportHeight();
        const int spanY = std::max(1, h - 200);
        const float baseY = 100.0f + static_cast<float>(GERand::rangeInt(0, spanY - 1));

        const float x = static_cast<float>(getViewportWidth()) + 96.0f;

        // i < x number of drones per pack
        for (int i = 0; i < 6; ++i)
        {
            spawnActor<EnemyDrone>(x + i * 40.0f, baseY, 0.0f); //i * distance between each drone
        }

        dronePackTimer = 5.0f;
    }

    // Stone asteroids
    if (stoneAsteroidTimer <= 0.0f)
    {
        const int h = getViewportHeight();
        const int spanY = std::max(1, h - 200);
        const float y = 100.0f + static_cast<float>(GERand::rangeInt(0, spanY - 1));

        const float x = static_cast<float>(getViewportWidth()) + 160.0f;
        spawnActor<AsteroidStoneBig>(x, y, -210.0f, 0.0f);

        stoneAsteroidTimer = 4.0f;
    }

    // Metal asteroids
    if (metalAsteroidTimer <= 0.0f)
    {
        const int h = getViewportHeight();
        const int spanY = std::max(1, h - 200);
        const float y = 100.0f + static_cast<float>(GERand::rangeInt(0, spanY - 1));

        // Spawn one of the three metal asteroid at random
        const int r = GERand::rangeInt(0, 2);
        if (r == 0)
        {
            const float x = static_cast<float>(getViewportWidth()) + 32.0f + 140.0f;
            spawnActor<AsteroidMetalSmall>(x, y, -240.0f, 0.0f);
        }
        else if (r == 1)
        {
            const float x = static_cast<float>(getViewportWidth()) + 64.0f + 140.0f;
            spawnActor<AsteroidMetalMedium>(x, y, -240.0f, 0.0f);
        }
        else
        {
            const float x = static_cast<float>(getViewportWidth()) + 96.0f + 140.0f;
            spawnActor<AsteroidMetalBig>(x, y, -240.0f, 0.0f);
        }

        metalAsteroidTimer = 6.5f;
    }

}

void XenonLevel::addScore(int delta)
{
    if (delta <= 0)
        return;

    score += delta;
    if (score > highScore)
        highScore = score;
}

void XenonLevel::onRender()
{
    
}