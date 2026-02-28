#pragma once

#include "Actor.h"

class SpaceShip;

// player companion
class Companion : public Actor
{
public:
    Companion(SpaceShip* owner, float offsetXPixels, float offsetYPixels);

    void beginPlay() override;
    void update(float dt) override;
    void onCollisionBegin(Actor* other) override;

    SpaceShip* getOwner() const { return owner; }

    int getWeaponLevel() const { return weaponLevel; }

private:
    void applyPickup(class PowerupPickup* p);
    void fireWeapon();
    void takeDamage(int dmg);

    SpaceShip* owner = nullptr;
    float offX = 0.0f;
    float offY = 0.0f;

    float animT = 0.0f;

    // Sprite size
    float w = 64.0f;
    float h = 64.0f;

    // Independent upgrades
    int weaponLevel = 1;

    // Health + invulnerability
    int maxHealth = 20;
    int health = 20;
    float invulnTimer = 0.0f;

    // Firing cadence
    float shootCooldown = 0.18f;
    float shootTimer = 0.0f;
};
