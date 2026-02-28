#pragma once

#include "Actor.h"

// rusher
class EnemyRusher : public Actor
{
public:
    EnemyRusher(float xPixels, float yPixels);
    ~EnemyRusher() override;

    void beginPlay() override;
    void update(float deltaTime) override;
    void onCollisionBegin(Actor* other) override;

private:
    int health = 30;

    float vx = -240.0f;
    float vy = 0.0f;
};
