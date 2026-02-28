#include "PlayerMissile.h"

#include "XenonLevel.h"
#include "CollisionLayers.h"
#include "Level.h"

#include "MissileExplosion.h"



PlayerMissile::PlayerMissile(float xPixels, float yPixels, int inTier)
{
    tier = inTier;
    if (tier < 1) tier = 1;
    if (tier > 3) tier = 3;
    speed = 800.0f;

    damage = 10;
    if (tier == 2) damage = 20;
    else if (tier == 3) damage = 40;

    setTag(Tag::PlayerProjectile);
    setPosition(xPixels, yPixels);
}

void PlayerMissile::beginPlay()
{
    loadSpriteSheet("graphics/missile.bmp", 16, 16, true);

    setRenderRotationDegrees(90.0f);
    addRowClip("fly", 0, (tier - 1) * 2, 2, 24.0f, true); //get bulet frames by tier
    playClip("fly", true);

    // Sprite size in pixels
    w = static_cast<float>(spriteSheet.getFrameWidth()) * spriteScaleX;
    h = static_cast<float>(spriteSheet.getFrameHeight()) * spriteScaleY;

    createDynamicBody(true);
    addBoxCollider(w * 0.5f, h * 0.5f, false, 1.0f,
        CollisionLayers::PlayerProjectile, CollisionLayers::Enemy, true);

    setLinearVelocityPixels(speed, 0.0f);
}

void PlayerMissile::update(float dt)
{
    lifeTime -= dt;

    setLinearVelocityPixels(speed, 0.0f);

    Actor::update(dt);

    if (lifeTime <= 0.0f)
        destroy();

    if (Level* lvl = getLevel())
    {
        if (getX() > lvl->getViewportWidth() + 64.0f)
            destroy();
    }
}

void PlayerMissile::onCollisionBegin(Actor* other)
{
    if (!other) return;

    if (Level* lvl = getLevel())
        lvl->spawnActor<MissileExplosion>(getX(), getY());

    if (other->getTag() == Tag::Enemy)
        destroy();
}
