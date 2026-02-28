#pragma once
#include "Level.h"

#include "SideWallsLayer.h"

class Texture;

class XenonLevel : public Level
{
public:
    void addScore(int delta);
    int getScore() const { return score; }
    int getHighScore() const { return highScore; }

    void tryDropPickup(float xPixels, float yPixels);

    void setPlayer(class SpaceShip* p) { player = p; }

protected:
    void onBeginPlay() override;
    void onUpdate(float deltaTime) override;
    void onRender() override;

private:
    SideWallsLayer sideWalls;
    float worldScrollSpeed = 120.0f;

    float lonerSpawnTimer = 0.0f;
    float rusherSpawnTimer = 0.0f;
    float dronePackTimer = 0.0f;

    float stoneAsteroidTimer = 0.0f;
    float metalAsteroidTimer = 0.0f;

    int score = 0;
    int highScore = 0;

    class UIScoreHUD* hud = nullptr;

    class SpaceShip* player = nullptr;
};
