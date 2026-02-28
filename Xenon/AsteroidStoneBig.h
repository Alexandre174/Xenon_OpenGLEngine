#pragma once

#include "Actor.h"

// large stone asteroid
class AsteroidStoneBig : public Actor
{
public:
    AsteroidStoneBig(float xPixels, float yPixels, float vxPixelsPerSec = -220.0f, float vyPixelsPerSec = 0.0f);

    void beginPlay() override;
    void update(float dt) override;
    void onCollisionBegin(Actor* other) override;

private:
    int health = 40;

    void split();

    float vx = -220.0f;
    float vy = 0.0f;
    float w = 96.0f;
    float h = 96.0f;
};
