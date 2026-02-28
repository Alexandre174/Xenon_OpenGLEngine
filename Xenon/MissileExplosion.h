#pragma once

#include "Actor.h"


class MissileExplosion : public Actor
{
public:
    MissileExplosion(float xPixels, float yPixels, float scale = 1.0f);

    void beginPlay() override;
    void update(float deltaTime) override;

private:
    float scale = 1.0f;
};
