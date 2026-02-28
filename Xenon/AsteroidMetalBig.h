#pragma once

#include "AsteroidMetal.h"

// big metal asteroid 96px
class AsteroidMetalBig : public AsteroidMetal
{
public:
    AsteroidMetalBig(float xPixels, float yPixels, float vxPixelsPerSec = -240.0f, float vyPixelsPerSec = 0.0f)
        : AsteroidMetal(xPixels, yPixels, vxPixelsPerSec, vyPixelsPerSec, 96) {}
};
