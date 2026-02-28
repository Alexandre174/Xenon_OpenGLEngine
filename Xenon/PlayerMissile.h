#pragma once

#include "Actor.h"

// Player projectile
class PlayerMissile : public Actor
{
public:
    PlayerMissile(float xPixels, float yPixels, int tier = 1);

    int getTier() const { return tier; }
    int getDamage() const { return damage; }

    void beginPlay() override;
    void update(float deltaTime) override;
    void onCollisionBegin(Actor* other) override;

private:
    int tier = 1;
    int damage = 10;

    float w = 16.0f;
    float h = 16.0f;

    float speed = 800.0f;
    float lifeTime = 3.0f;

};
