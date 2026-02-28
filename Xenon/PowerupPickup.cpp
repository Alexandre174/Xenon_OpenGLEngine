#include "PowerupPickup.h"

#include <algorithm>

#include "CollisionLayers.h"
#include "Level.h"

PowerupPickup::PowerupPickup(float xPixels, float yPixels, Type t)
    : type(t)
{
    setTag(Tag::World);
    setPosition(xPixels, yPixels);
}

void PowerupPickup::beginPlay()
{
    const char* bmp = "graphics/PUWeapon.bmp";
    switch (type)
    {
    case Type::Weapon:bmp = "graphics/PUWeapon.bmp"; break;
    case Type::Shield:bmp = "graphics/PUShield.bmp"; break;
    case Type::Companion:bmp = "graphics/clone.bmp"; break;
    }

    loadSpriteSheet(bmp, 32, 32, true);
    setSpriteScale(1.0f);

    if (type == Type::Companion)
    {
        addRowClip("idle", 0, 0, 16, 10.f, true);
        playClip("idle", true);
    }
    else
    {
        addRowClip("spin", 0, 0, 8, 10.0f, true);
        playClip("spin", true);
    }

    const float w = static_cast<float>(spriteSheet.getFrameWidth()) * spriteScaleX;
    const float h = static_cast<float>(spriteSheet.getFrameHeight()) * spriteScaleY;


    createDynamicBody(true);
    addBoxCollider(w * 0.5f, h * 0.5f, false, 1.0f,
        CollisionLayers::Pickup,
        CollisionLayers::Player | CollisionLayers::Companion,
        true);

    setLinearVelocityPixels(-speedLeft, 0.0f);
}

void PowerupPickup::update(float dt)
{
    lifeTime -= dt;
    setLinearVelocityPixels(-speedLeft, 0.0f);

    Actor::update(dt);

    if (lifeTime <= 0.0f)
        destroy();

    if (Level* lvl = getLevel())
    {
        if (getX() < -128.0f)
            destroy();
    }
}
