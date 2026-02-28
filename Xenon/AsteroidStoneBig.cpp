#include "AsteroidStoneBig.h"

#include "AsteroidStoneMedium.h"
#include "CollisionLayers.h"
#include "Explosion.h"
#include "PlayerMissile.h"
#include "Level.h"
#include "XenonLevel.h"
#include "Random.h"

#include <vector>

AsteroidStoneBig::AsteroidStoneBig(float xPixels, float yPixels, float vxPixelsPerSec, float vyPixelsPerSec)
    : vx(vxPixelsPerSec), vy(vyPixelsPerSec)
{
    setTag(Tag::Enemy);
    setPosition(xPixels, yPixels);
}

void AsteroidStoneBig::beginPlay()
{
    loadSpriteSheet("graphics/SAster96.bmp", 96, 96, true);
    setRenderRotationDegrees(90.0f);

    addRowClip("spin", 0, 0, 25, 10.0f, true);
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

void AsteroidStoneBig::update(float dt)
{
    setLinearVelocityPixels(vx, vy);
    Actor::update(dt);

    if (Level* lvl = getLevel())
    {
        if (getX() < -w - 200.0f)
            destroy();
    }
}

void AsteroidStoneBig::split()
{
    if (Level* lvl = getLevel())
    {

        const bool spawnUp = (GERand::rangeInt(0, 1) == 1);
        const bool spawnDown = (GERand::rangeInt(0, 1) == 1);
        const bool spawnMidle = (GERand::rangeInt(0, 1) == 1);
        if (spawnMidle)
            lvl->spawnActor<AsteroidStoneMedium>(getX(), getY(), -200.f, 0.f);

        if (spawnUp)
            lvl->spawnActor<AsteroidStoneMedium>(getX(), getY() - 6.0f, -200.f, -100.f);

        if (spawnDown)
            lvl->spawnActor<AsteroidStoneMedium>(getX(), getY() + 6.0f, -200.f,100.f);
    }
}

void AsteroidStoneBig::onCollisionBegin(Actor* other)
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
            lvl->spawnActor<Explosion>(getX(), getY(), 1.0f);

        if (XenonLevel* xl = dynamic_cast<XenonLevel*>(getLevel()))
            xl->addScore(50);

        split();
        destroy();
    }
}
