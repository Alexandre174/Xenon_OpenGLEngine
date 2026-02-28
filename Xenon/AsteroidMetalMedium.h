#pragma once

#include "AsteroidMetal.h"

// medium metal asteroid 64px
class AsteroidMetalMedium : public AsteroidMetal
{
public:
    AsteroidMetalMedium(float xPixels, float yPixels, float vxPixelsPerSec = -240.0f, float vyPixelsPerSec = 0.0f)
        : AsteroidMetal(xPixels, yPixels, vxPixelsPerSec, vyPixelsPerSec, 64) {}
};
