
#include "AsteroidMetal.h"

#include "CollisionLayers.h"
#include "Explosion.h"
#include "Level.h"

#include <algorithm>
#include <vector>

AsteroidMetal::AsteroidMetal(float xPixels, float yPixels, float vxPixelsPerSec, float vyPixelsPerSec, int inSizePixels)
    : vx(vxPixelsPerSec), vy(vyPixelsPerSec)
{
    // Clamp to supported sizes.
    sizePx = (inSizePixels == 32 || inSizePixels == 96) ? inSizePixels : 64;
    setTag(Tag::Enemy);
    setPosition(xPixels, yPixels);
}

void AsteroidMetal::beginPlay()
{
    const char* bmp = "graphics/MAster64.bmp";  //select the asteroid sprite based on size
    if (sizePx == 32) bmp = "graphics/MAster32.bmp";
    else if (sizePx == 96) bmp = "graphics/MAster96.bmp";

    loadSpriteSheet(bmp, sizePx, sizePx, true);
    setRenderRotationDegrees(90.0f);


    const int frameCount = std::max(1, spriteSheet.getColumns() * spriteSheet.getRows()); //get spritsheet size so that it adapts the animation size for each asteroid
    std::vector<int> frames;
    frames.reserve(frameCount);
    for (int i = 0; i < frameCount; ++i) frames.push_back(i);
    addClipFrames("spin", frames, 10.0f, true);
    playClip("spin", true);

    w = static_cast<float>(spriteSheet.getFrameWidth()) * spriteScaleX;
    h = static_cast<float>(spriteSheet.getFrameHeight()) * spriteScaleY;

    createDynamicBody(true);
    addBoxCollider(w * 0.5f, h * 0.5f, false, 1.0f,
        CollisionLayers::Enemy,
        CollisionLayers::Player | CollisionLayers::Companion | CollisionLayers::PlayerProjectile,
        true);

    setLinearVelocityPixels(vx, vy);
}

void AsteroidMetal::update(float dt)
{
    setLinearVelocityPixels(vx, vy);
    Actor::update(dt);

    if (Level* lvl = getLevel())
    {
        if (getX() < -w - 200.0f)
            destroy();
    }
}

void AsteroidMetal::onCollisionBegin(Actor* other)
{
    if (!other) return;

    // in case of colision with player bullet just play explosion animation
    if (other->getTag() == Tag::PlayerProjectile)
    {
        other->destroy();
    }
}
