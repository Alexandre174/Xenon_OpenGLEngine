#include "EnemyBullet.h"

#include "CollisionLayers.h"
#include "Explosion.h"
#include "Level.h"


EnemyBullet::EnemyBullet(float xPixels, float yPixels)
{
    setTag(Tag::EnemyProjectile);
    setPosition(xPixels, yPixels);
}

EnemyBullet::~EnemyBullet() = default;

void EnemyBullet::beginPlay()
{
    loadSpriteSheet("graphics/EnWeap6.bmp", 16, 16, true);

    setRenderRotationDegrees(90.0f);
    setSpriteScale(1.0f);
    addRowClip("fly", 0, 0, 8, 18.0f, true);
    playClip("fly");

    createDynamicBody(true);
    addBoxCollider(8.0f, 8.0f, false, 1.0f,
                   CollisionLayers::EnemyProjectile,
                   CollisionLayers::Player | CollisionLayers::Companion | CollisionLayers::PlayerProjectile,
                   true);

    setLinearVelocityPixels(-speed, 0.0f);
}

void EnemyBullet::update(float deltaTime)
{
    Actor::update(deltaTime);

    lifeTime -= deltaTime;
    if (lifeTime <= 0.0f)
        destroy();

    if (Level* lvl = getLevel())
    {
        if (getX() + 16.0f < -32.0f)
            destroy();
        (void)lvl;
    }
}

void EnemyBullet::onCollisionBegin(Actor* other)
{
    if (other && other->getTag() == Tag::Player)
    {
        if (Level* lvl = getLevel())
            lvl->spawnActor<Explosion>(getX(), getY(), 0.8f);
    }
    destroy();
}
