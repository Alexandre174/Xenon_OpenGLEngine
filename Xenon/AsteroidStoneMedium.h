#pragma once

#include "Actor.h"

// medium stone asteroid
class AsteroidStoneMedium : public Actor
{
public:
    AsteroidStoneMedium(float xPixels, float yPixels, float vxPixelsPerSec = -240.0f, float vyPixelsPerSec = 0.0f);

    void beginPlay() override;
    void update(float dt) override;
    void onCollisionBegin(Actor* other) override;

private:
    int health = 20;

    void split();

    float vx = -240.0f;
    float vy = 0.0f;
    float w = 64.0f;
    float h = 64.0f;
};
