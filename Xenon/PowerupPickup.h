#pragma once

#include "Actor.h"

// pickup for player and companions
class PowerupPickup : public Actor
{
public:
    enum class Type
    {
        Weapon,
        Shield,
        Companion,
    };

    PowerupPickup(float xPixels, float yPixels, Type t);

    void beginPlay() override;
    void update(float dt) override;

    Type getType() const { return type; }

private:
    Type type;
    float lifeTime = 12.0f;
    float speedLeft = 140.0f;
};
