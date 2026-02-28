#include "MissileExplosion.h"

#include <vector>

MissileExplosion::MissileExplosion(float xPixels, float yPixels, float inScale)
{
    setTag(Tag::Effect);
    setPosition(xPixels, yPixels);
    scale = inScale;
}

void MissileExplosion::beginPlay()
{
    loadSpriteSheet("graphics/explode16.bmp", 16, 16, true);

    setRenderRotationDegrees(90.0f);
    setSpriteScale(scale);


    addRowClip("boom", 0, 0, 10, 30.0f, false);
    playClip("boom", true);
}

void MissileExplosion::update(float deltaTime)
{
    Actor::update(deltaTime);

    // Destroy after the animation finishes
    if (isAnimationFinished())
        destroy();
}
