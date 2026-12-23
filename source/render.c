#include <nds.h>
#include <stdio.h>

#include "render.h"
#include "map.h"

static PrintConsole topConsole;
static PrintConsole bottomConsole;

void renderInit(void)
{
    videoSetMode(MODE_0_2D);
    videoSetModeSub(MODE_0_2D);

    lcdMainOnTop();

    vramSetBankA(VRAM_A_MAIN_BG);
    vramSetBankC(VRAM_C_SUB_BG);

    consoleInit(&topConsole, 0,
                BgType_Text4bpp,
                BgSize_T_256x256,
                31, 0, true, true);

    consoleInit(&bottomConsole, 0,
                BgType_Text4bpp,
                BgSize_T_256x256,
                22, 3, false, true);
}

PrintConsole *renderBottomConsole(void)
{
    return &bottomConsole;
}

void renderDrawTop(const Player *player)
{
    int cameraX = player->x - 16;
    int cameraY = player->y - 12;

    if (cameraX < 0)
        cameraX = 0;

    if (cameraY < 0)
        cameraY = 0;

    if (cameraX > MAP_WIDTH - 32)
        cameraX = MAP_WIDTH - 32;

    if (cameraY > MAP_HEIGHT - 24)
        cameraY = MAP_HEIGHT - 24;

    consoleSelect(&topConsole);
    consoleClear();

    iprintf("VICE CITY - GTA 6 DS\n");

    for (int y = 0; y < 23; y++)
    {
        for (int x = 0; x < 32; x++)
        {
            int worldX = cameraX + x;
            int worldY = cameraY + y;

            if (worldX == player->x &&
                worldY == player->y)
            {
                iprintf("@");
            }
            else
            {
                iprintf("%c", mapGetSymbol(worldX, worldY));
            }
        }

        iprintf("\n");
    }
}
