#include "BoberEngine.h"
#include "XenonLevel.h"
#include "SpaceShip.h"

int main()
{
    XenonLevel myLevel;

    SpaceShip ship;
    myLevel.addActor(&ship);
    myLevel.setPlayer(&ship);

    BoberEngine engine;
    engine.setCurrentLevel(&myLevel);

    engine.setWindowTitle("Xenon Open GL Version");

    engine.startGame();
    engine.shutDown();

    return 0;
}
