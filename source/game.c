#include <nds.h>

#include "game.h"
#include "player.h"
#include "render.h"
#include "gps.h"
#include "map.h"

static Player player;

void gameInit(void)
{
    mapInit();
    playerInit(&player);
    renderInit();

    renderDrawTop(&player);
    gpsDraw(&player);
}

void gameLoop(void)
{
    int movementDelay = 0;

    while (1)
    {
        scanKeys();

        unsigned int keys = keysHeld();

        if (movementDelay > 0)
            movementDelay--;

        if (movementDelay == 0)
        {
            if (playerUpdate(&player, keys))
            {
                renderDrawTop(&player);
                gpsDraw(&player);

                movementDelay = 8;
            }
        }

        swiWaitForVBlank();
    }
}
