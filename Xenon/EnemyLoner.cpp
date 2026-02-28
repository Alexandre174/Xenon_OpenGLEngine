#include "EnemyLoner.h"

#include "CollisionLayers.h"
#include "EnemyBullet.h"
#include "Explosion.h"
#include "PlayerMissile.h"
#include "XenonLevel.h"

#include <cmath>

#include "Random.h"

int EnemyLoner::sAliveCount = 0;

int EnemyLoner::getAliveCount()
{
    return sAliveCount;
}

EnemyLoner::EnemyLoner(float xPixels, float yPixels)
{
    ++sAliveCount;

    setTag(Tag::Enemy);
    setPosition(xPixels, yPixels);

    vy = 140.0f + GERand::rangeFloat(0.0f, 60.0f);
    if (GERand::rangeInt(0, 1) == 0)
        vy = -vy;
    fireTimer = 2.0f;
}

EnemyLoner::~EnemyLoner()
{
    --sAliveCount;
}

void EnemyLoner::beginPlay()
{
    loadSpriteSheet("graphics/LonerA.bmp", 64, 64, true);

    setRenderRotationDegrees(0.0f);
    addRowClip("idle", 0, 0, 16, 10.0f, true);
    playClip("idle");

    createDynamicBody(true);
    addBoxCollider(32.0f, 32.0f, false, 1.0f,
                   CollisionLayers::Enemy,
                   CollisionLayers::Player | CollisionLayers::Companion | CollisionLayers::PlayerProjectile,
                   true);

    setLinearVelocityPixels(0.0f, vy);
}

void EnemyLoner::update(float deltaTime)
{
    Actor::update(deltaTime);

    Level* lvl = getLevel();
    if (!lvl)
        return;

    const float minY = 80.0f;
    const float maxY = static_cast<float>(lvl->getViewportHeight()) - 80.0f - 64.0f;

    if (getY() < minY)
        vy = std::abs(vy);
    else if (getY() > maxY)
        vy = -std::abs(vy);

    setLinearVelocityPixels(0.0f, vy);

    // Fire occasionally
    fireTimer -= deltaTime;
    if (fireTimer <= 0.0f)
    {
        const float bx = getX() - 8.0f;
        const float by = getY() + 64.0f * 0.5f - 8.0f;
        lvl->spawnActor<EnemyBullet>(bx, by);

        fireTimer = 2.0f;
    }
}

void EnemyLoner::onCollisionBegin(Actor* other)
{
    if (!other)
        return;

    if (other->getTag() == Tag::PlayerProjectile)
    {
        int dmg = 10;
        if (PlayerMissile* m = dynamic_cast<PlayerMissile*>(other))
            dmg = m->getDamage();

        other->destroy();
        health -= dmg;

        if (health > 0)
        {
            startBlink(0.15f);
            return;
        }

        if (Level* lvl = getLevel())
            lvl->spawnActor<Explosion>(getX(), getY());

        if (XenonLevel* xl = dynamic_cast<XenonLevel*>(getLevel()))
        {
            xl->addScore(100);
            xl->tryDropPickup(getX(), getY());
        }

        destroy();
    }
}
