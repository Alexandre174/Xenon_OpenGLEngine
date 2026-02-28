#include "EnemyDrone.h"

#include "CollisionLayers.h"
#include "Explosion.h"
#include "PlayerMissile.h"
#include "Level.h"
#include "XenonLevel.h"

#include <cmath>

EnemyDrone::EnemyDrone(float xPixels, float yPixels, float phaseOffset)
{
    setTag(Tag::Enemy);
    setPosition(xPixels, yPixels);

    baseY = yPixels;

}

EnemyDrone::~EnemyDrone() = default;

void EnemyDrone::beginPlay()
{
    loadSpriteSheet("graphics/drone.bmp", 32, 32, true);

    setSpriteScale(1.0f);

    setRenderRotationDegrees(90.0f);
    addRowClip("fly", 0, 0, 16, 10.0f, true);
    playClip("fly");

    createDynamicBody(true);

    const float w = static_cast<float>(spriteSheet.getFrameWidth()) * spriteScaleX;
    const float h = static_cast<float>(spriteSheet.getFrameHeight()) * spriteScaleY;
    addBoxCollider(w * 0.5f, h * 0.5f, false, 1.0f,
                   CollisionLayers::Enemy,
                   CollisionLayers::Player | CollisionLayers::Companion | CollisionLayers::PlayerProjectile,
                   true);

    baseY = getY();
}

void EnemyDrone::update(float deltaTime)
{
    Actor::update(deltaTime);

    const float y = baseY + std::sin(getX() * freq) * ampY;
    teleportPixels(getX() + speedX * deltaTime, y, true);

    if (Level* lvl = getLevel())
    {
        if (getX() < -200.0f)
            destroy();
        (void)lvl;
    }
}

void EnemyDrone::onCollisionBegin(Actor* other)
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
            xl->addScore(200);
            xl->tryDropPickup(getX(), getY());
        }

        destroy();
    }
}
