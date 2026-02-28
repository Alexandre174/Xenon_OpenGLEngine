#include "Companion.h"

#include <algorithm>

#include "CollisionLayers.h"
#include "Explosion.h"
#include "Level.h"
#include "PlayerMissile.h"
#include "PowerupPickup.h"
#include "SpaceShip.h"

Companion::Companion(SpaceShip* inOwner, float offsetXPixels, float offsetYPixels)
    : owner(inOwner), offX(offsetXPixels), offY(offsetYPixels)
{
    // treated as a player
    setTag(Tag::Player);
}

void Companion::beginPlay()
{
    loadSpriteSheet("graphics/clone.bmp", 32, 32, true);
    setSpriteScale(1.0f);
    setRenderRotationDegrees(90.0f);

    addRowClip("idle", 0, 0, 16, 10.0f, true);

    playClip("idle", true);


    w = static_cast<float>(spriteSheet.getFrameWidth()) * spriteScaleX;
    h = static_cast<float>(spriteSheet.getFrameHeight()) * spriteScaleY;


    weaponLevel = 1;

    maxHealth = 60;
    health = maxHealth;
    invulnTimer = 0.0f;
    shootTimer = 0.0f;

    createDynamicBody(true);
    addBoxCollider(w * 0.5f, h * 0.5f, false, 1.0f,
        CollisionLayers::Companion,
        CollisionLayers::Enemy | CollisionLayers::EnemyProjectile | CollisionLayers::Pickup,
        true);
}

void Companion::update(float dt)
{
    if (!owner || owner->isPendingDestroy()) //destroy companion if player dies
    {
        destroy();
        return;
    }

    invulnTimer = std::max(0.0f, invulnTimer - dt);
    shootTimer = std::max(0.0f, shootTimer - dt);

    // Follow the player
    animT += dt;
    const float x = owner->getX() + offX + std::sin(animT * 2) *20;
    const float y = owner->getY() + offY;
    teleportPixels(x, y, true);

    // Fire while the player is shooting
    const float cooldown = std::max(0.05f, shootCooldown);
    if (owner->isFiringGun() && shootTimer <= 0.0f)
    {
        fireWeapon();
        shootTimer = cooldown;
    }

    Actor::update(dt);
}

void Companion::fireWeapon()
{
    Level* lvl = getLevel();
    if (!lvl) return;

    auto spawnFrom = [&](float sx, float sy)
    {
        lvl->spawnActor<PlayerMissile>(sx, sy, weaponLevel);
    };

    const float midY = getY() + h * 0.5f - 8.0f;
    spawnFrom(getX() + w, midY);
}

void Companion::applyPickup(PowerupPickup* p)
{
    if (!p) return;

    using Type = PowerupPickup::Type;
    switch (p->getType())
    {
    case Type::Weapon:
        weaponLevel = std::min(3, weaponLevel + 1);
        break;
    case Type::Shield:
        health = maxHealth;
        startBlink(0.25f, 0.06f);
        break;
    case Type::Companion:
        //do nothing a companion donst have companions
        return;
    }

    p->destroy();
}

void Companion::takeDamage(int dmg)
{
    if (dmg <= 0) return;

    health -= dmg;

    if (health > 0)
    {
        invulnTimer = 0.6f;
        startBlink(0.6f);
        return;
    }

    if (Level* lvl = getLevel())
        lvl->spawnActor<Explosion>(getX(), getY(), 0.85f);

    destroy();
}

void Companion::onCollisionBegin(Actor* other)
{
    if (!other) return;

    if (PowerupPickup* p = dynamic_cast<PowerupPickup*>(other))
    {
        applyPickup(p);
        return;
    }

    if (invulnTimer > 0.0f) return;

    const Tag t = other->getTag();
    if (t != Tag::Enemy && t != Tag::EnemyProjectile) return;

    const int dmg = (t == Tag::EnemyProjectile) ? 20 : 40;
    takeDamage(dmg);

    if (t == Tag::EnemyProjectile)
        other->destroy();
}
