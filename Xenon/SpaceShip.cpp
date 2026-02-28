#include "SpaceShip.h"

#include <algorithm>
#include <cmath>

#include "Input.h"
#include "Level.h"
#include "CollisionLayers.h"

#include "PlayerMissile.h"
#include "Explosion.h"

#include "PowerupPickup.h"
#include "Companion.h"

#include "XenonLevel.h"

namespace
{
    float Deadzone(float v, float dz = 0.20f) { return (v > -dz && v < dz) ? 0.0f : v; }
    float Clamp(float v, float lo, float hi) { return (v < lo) ? lo : (v > hi) ? hi : v; }
}

void SpaceShip::resetPowerups(bool destroyCompanions)
{
    weaponLevel = 1;

    if (destroyCompanions)
    {
        if (companionA) companionA->destroy();
        if (companionB) companionB->destroy();
        companionA = nullptr;
        companionB = nullptr;
    }
}

void SpaceShip::beginPlay()
{
    setTag(Tag::Player);

    health = maxHealth;
    lives = maxLives;
    resetPowerups(true);

    loadSpriteSheet("graphics/Ship1.bmp", 64, 64, true);

    setRenderRotationDegrees(90.0f);

    w = static_cast<float>(spriteSheet.getFrameWidth()) * spriteScaleX;
    h = static_cast<float>(spriteSheet.getFrameHeight()) * spriteScaleY;

    setDrawSize(w, h);

    cols = std::max(1, spriteSheet.getColumns());
    centerCol = cols / 2;
    maxBankOffset = std::min(centerCol, (cols - 1) - centerCol);
    frameIndex = centerCol;
    setStaticFrame(frameIndex);

    float vh = 720.0f;
    if (Level* lvl = getLevel())
        vh = static_cast<float>(lvl->getViewportHeight());

    setPosition(64.0f, vh * 0.5f - h * 0.5f);

    createDynamicBody(true);
    addBoxCollider(w * 0.5f, h * 0.5f, false, 1.0f, CollisionLayers::Player,
        CollisionLayers::World | CollisionLayers::Enemy | CollisionLayers::EnemyProjectile | CollisionLayers::Pickup, true);
}

void SpaceShip::takeDamage(int dmg)
{
    if (dmg <= 0)
        return;

    health -= dmg;

    if (health > 0)
    {
        invulnTimer = 1.0f;
        startBlink(1.0f);
        return;
    }

    // Death
    if (Level* lvl = getLevel())
        lvl->spawnActor<Explosion>(getX(), getY(), 1.0f);

    lives = std::max(0, lives - 1);

    // Game over
    if (lives <= 0)
    {
        if (XenonLevel* xl = dynamic_cast<XenonLevel*>(getLevel()))
            xl->setPlayer(nullptr);

        health = 0;
        destroy();
        return;
    }

    // Respawn
    resetPowerups(true);

    health = maxHealth;

    float vh = 720.0f;
    if (Level* lvl = getLevel())
        vh = static_cast<float>(lvl->getViewportHeight());

    teleportPixels(64.0f, vh * 0.5f - h * 0.5f, true);

    invulnTimer = 1.0f;
    startBlink(1.0f);
}

void SpaceShip::update(float dt)
{
    Actor::update(dt);
    Input& in = Input::Get();

    if (companionA && companionA->isPendingDestroy()) companionA = nullptr;
    if (companionB && companionB->isPendingDestroy()) companionB = nullptr;

    float dx = 0.0f;
    float dy = 0.0f;

    if (in.isKeyDown(Input::Key::A) || in.isKeyDown(Input::Key::Left))  dx -= 1.0f;
    if (in.isKeyDown(Input::Key::D) || in.isKeyDown(Input::Key::Right)) dx += 1.0f;
    if (in.isKeyDown(Input::Key::W) || in.isKeyDown(Input::Key::Up))    dy -= 1.0f;
    if (in.isKeyDown(Input::Key::S) || in.isKeyDown(Input::Key::Down))  dy += 1.0f;

    if (in.hasGamepad())
    {
        dx += Deadzone(in.getAxis(Input::PadAxis::LeftX));
        dy += Deadzone(in.getAxis(Input::PadAxis::LeftY));
    }

    const float lenSq = dx * dx + dy * dy;
    if (lenSq > 1.0f)
    {
        const float inv = 1.0f / std::sqrt(lenSq);
        dx *= inv;
        dy *= inv;
    }

    // frame based on sideways speed
    const float targetBank = Clamp(dy, -1.0f, 1.0f);
    const float k = std::min(1.0f, bankLerpSpeed * dt);
    bank += (targetBank - bank) * k;

    if (spriteSheet.isValid() && maxBankOffset > 0)
    {
        int col = centerCol + static_cast<int>(std::lround(bank * maxBankOffset));
        if (col < 0) col = 0;
        if (col > cols - 1) col = cols - 1;
        frameIndex = col;
        setStaticFrame(frameIndex);
    }

    setLinearVelocityPixels(dx * speed, dy * speed);

    shootTimer = std::max(0.0f, shootTimer - dt);
    invulnTimer = std::max(0.0f, invulnTimer - dt);

    //shooting
    bool fireDown = in.isKeyDown(Input::Key::Space);
    if (in.hasGamepad())
        fireDown = fireDown || in.isButtonDown(Input::PadButton::RightShoulder) || in.isButtonDown(Input::PadButton::South);

    if (!firing && fireDown) firing = true;
    if (firing && !fireDown) firing = false;

    const float cooldown = std::max(0.05f, shootCooldown);
    if (firing && shootTimer <= 0.0f)
    {
        fireWeapon();
        shootTimer = cooldown;
    }
}

void SpaceShip::fireWeapon()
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

void SpaceShip::applyPickup(PowerupPickup* p)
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
        if (companionA && companionA->isPendingDestroy()) companionA = nullptr;
        if (companionB && companionB->isPendingDestroy()) companionB = nullptr;


        const float compOffX = w + 16.0f;        
        const float compOffYTop = -40.0f;
        const float compOffYBottom = h + 8.0f;

        if (!companionA)
        {
            companionA = getLevel()->spawnActor<Companion>(this, compOffX, compOffYTop);
        }
        else if (!companionB)
        {
            companionB = getLevel()->spawnActor<Companion>(this, compOffX, compOffYBottom);
        }
        else
        {
            companionA->destroy();
            companionA = getLevel()->spawnActor<Companion>(this, compOffX, compOffYTop);
        }
        break;
    }
}

void SpaceShip::onCollisionBegin(Actor* other) 
{
    if (!other) return;

    // Pickups
    if (PowerupPickup* p = dynamic_cast<PowerupPickup*>(other))
    {
        applyPickup(p);
        p->destroy();
        return;
    }

    if (invulnTimer > 0.0f) return;
    const Tag t = other->getTag();
    if (t != Tag::Enemy && t != Tag::EnemyProjectile) return;

    // Damage
    const int dmg = (t == Tag::EnemyProjectile) ? 20 : 40;
    takeDamage(dmg);

    if (t == Tag::EnemyProjectile) other->destroy();
}
