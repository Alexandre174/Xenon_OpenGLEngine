#include "Explosion.h"

#include <vector>

Explosion::Explosion(float xPixels, float yPixels, float inScale)
{
    setTag(Tag::Effect);
    setPosition(xPixels, yPixels);
    scale = inScale;
}

void Explosion::beginPlay()
{
    loadSpriteSheet("graphics/explode64.bmp", 64, 64, true);

    setRenderRotationDegrees(90.0f);
    setSpriteScale(scale);


    addRowClip("boom", 0, 0, 10, 30.0f, false);
    playClip("boom", true);
}

void Explosion::update(float deltaTime)
{
    Actor::update(deltaTime);

    // Destroy after the animation finishes
    if (isAnimationFinished())
        destroy();
}
