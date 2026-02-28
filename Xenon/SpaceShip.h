#pragma once
#include "Actor.h"

// Player ship 
class SpaceShip : public Actor
{
public:
    void beginPlay() override;
    void update(float deltaTime) override;

    void onCollisionBegin(Actor* other) override;

    bool isFiringGun() const { return firing; }

    int getHealth() const { return health; }
    int getMaxHealth() const { return maxHealth; }
    int getLives() const { return lives; }
    int getMaxLives() const { return maxLives; }

private:
    void fireWeapon();
    void applyPickup(class PowerupPickup* p);
    void takeDamage(int dmg);
    void resetPowerups(bool destroyCompanions);

    float speed = 350.0f; // pixels per second

    int frameIndex = 0;

    int cols = 1;
    int centerCol = 0;
    int maxBankOffset = 0;
    float bank = 0.0f;
    float bankLerpSpeed = 18.0f;

    // size used for movement bounds and collider
    float w = 40.0f;
    float h = 40.0f;

    float shootCooldown = 0.18f;
    float shootTimer = 0.0f;
    float invulnTimer = 0.0f;

    bool firing = false;

    // Weapon upgrade level
    int weaponLevel = 1;       


    // life
    int maxHealth = 100;
    int health = 100;
    int maxLives = 3;
    int lives = 3;

    // player companions
    class Companion* companionA = nullptr;
    class Companion* companionB = nullptr;
};
