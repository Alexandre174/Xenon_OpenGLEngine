#include "EnemyRusher.h"

#include "CollisionLayers.h"
#include "Explosion.h"
#include "PlayerMissile.h"
#include "Level.h"
#include "XenonLevel.h"


EnemyRusher::EnemyRusher(float xPixels, float yPixels)
{
    setTag(Tag::Enemy);
    setPosition(xPixels, yPixels);
}

EnemyRusher::~EnemyRusher() = default;

void EnemyRusher::beginPlay()
{

    loadSpriteSheet("graphics/rusher.bmp", 64, 32, true);

    setRenderRotationDegrees(90.0f);
    addRowClip("fly", 0, 0, 24, 10.0f, true);
    playClip("fly");

    createDynamicBody(true);
    addBoxCollider(32.0f, 16.0f, false, 1.0f,
                   CollisionLayers::Enemy,
                   CollisionLayers::Player | CollisionLayers::Companion | CollisionLayers::PlayerProjectile,
                   true);

    setLinearVelocityPixels(vx, vy);
}

void EnemyRusher::update(float deltaTime)
{
    Actor::update(deltaTime);

    setLinearVelocityPixels(vx, vy);

    if (Level* lvl = getLevel())
    {
        if (getX() < -200.0f)
            destroy();
        (void)lvl;
    }
}

void EnemyRusher::onCollisionBegin(Actor* other)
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
            xl->addScore(150);
            xl->tryDropPickup(getX(), getY());
        }

        destroy();
    }
}
