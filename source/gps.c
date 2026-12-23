#include <nds.h>
#include <stdio.h>

#include "gps.h"
#include "render.h"
#include "map.h"

void gpsDraw(const Player *player)
{
    PrintConsole *gpsConsole = renderBottomConsole();

    int startX = player->x - 32;
    int startY = player->y - 24;

    consoleSelect(gpsConsole);
    consoleClear();

    iprintf("       GPS / MAP\n");

    for (int y = 0; y < 23; y++)
    {
        for (int x = 0; x < 32; x++)
        {
            int worldX = startX + (x * 2);
            int worldY = startY + (y * 2);

            if (x == 16 && y == 11)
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
