#include "AsteroidStoneSmall.h"

#include "CollisionLayers.h"
#include "Explosion.h"
#include "PlayerMissile.h"
#include "Level.h"
#include "XenonLevel.h"

#include <vector>

AsteroidStoneSmall::AsteroidStoneSmall(float xPixels, float yPixels, float vxPixelsPerSec, float vyPixelsPerSec)
    : vx(vxPixelsPerSec), vy(vyPixelsPerSec)
{
    setTag(Tag::Enemy);
    setPosition(xPixels, yPixels);
}

void AsteroidStoneSmall::beginPlay()
{
    loadSpriteSheet("graphics/SAster32.bmp", 32, 32, true);
    setRenderRotationDegrees(90.0f);

    addRowClip("spin", 0, 0, 24, 10.0f, true);
    playClip("spin", true);

    w = static_cast<float>(spriteSheet.getFrameWidth()) * spriteScaleX;
    h = static_cast<float>(spriteSheet.getFrameHeight()) * spriteScaleY;

    createDynamicBody(true);
    addBoxCollider(w * 0.5f, h * 0.5f, false, 1.0f,
        CollisionLayers::Enemy,
        CollisionLayers::Player | CollisionLayers::Companion | CollisionLayers::PlayerProjectile,
        true);

    setLinearVelocityPixels(vx, vy);
}

void AsteroidStoneSmall::update(float dt)
{
    setLinearVelocityPixels(vx, vy);
    Actor::update(dt);

    if (Level* lvl = getLevel())
    {
        if (getX() < -w - 200.0f)
            destroy();
    }
}

void AsteroidStoneSmall::onCollisionBegin(Actor* other)
{
    if (!other) return;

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
            lvl->spawnActor<Explosion>(getX(), getY(), 0.6f);

        if (XenonLevel* xl = dynamic_cast<XenonLevel*>(getLevel()))
            xl->addScore(10);

        destroy();
    }
}
