#pragma once

#include "Actor.h"

// player life icon
class UILifeIcon : public Actor
{
public:
    UILifeIcon(float xPixels, float yPixels);

    void beginPlay() override;

private:
    float px = 0.0f;
    float py = 0.0f;
};
