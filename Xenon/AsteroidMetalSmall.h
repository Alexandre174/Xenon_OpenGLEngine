#pragma once

#include "AsteroidMetal.h"

// small metal asteroid 32px
class AsteroidMetalSmall : public AsteroidMetal
{
public:
    AsteroidMetalSmall(float xPixels, float yPixels, float vxPixelsPerSec = -240.0f, float vyPixelsPerSec = 0.0f)
        : AsteroidMetal(xPixels, yPixels, vxPixelsPerSec, vyPixelsPerSec, 32) {}
};
