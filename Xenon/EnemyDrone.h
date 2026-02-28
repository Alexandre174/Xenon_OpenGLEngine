#pragma once

#include "Actor.h"

// Drone enemy
class EnemyDrone : public Actor
{
public:
    EnemyDrone(float xPixels, float yPixels, float phaseOffset = 0.0f);
    ~EnemyDrone() override;

    void beginPlay() override;
    void update(float deltaTime) override;
    void onCollisionBegin(Actor* other) override;

private:
    int health = 20;

    float baseY = 0.0f;

    float speedX = -200.0f;   // speed
    float ampY = 40.0f;       // sine amplitude
    float freq = 0.020f;      // frequency of sine
};
