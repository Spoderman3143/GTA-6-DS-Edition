#include <nds.h>

#include "player.h"
#include "map.h"

void playerInit(Player *player)
{
    player->x = 8;
    player->y = 8;
}

int playerUpdate(Player *player, unsigned int keys)
{
    int newX = player->x;
    int newY = player->y;

    if (keys & KEY_UP)
        newY--;

    else if (keys & KEY_DOWN)
        newY++;

    else if (keys & KEY_LEFT)
        newX--;

    else if (keys & KEY_RIGHT)
        newX++;

    if (newX == player->x && newY == player->y)
        return 0;

    if (mapIsWalkable(newX, newY))
    {
        player->x = newX;
        player->y = newY;

        return 1;
    }

    return 0;
}
