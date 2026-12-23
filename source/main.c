
#include <nds.h>
#include <stdio.h>

int main(void)
{
    consoleDemoInit();

    int playerX = 15;
    int playerY = 7;

    // Draw the screen once
    consoleClear();

    iprintf("GTA 6 DS EDITION\n");
    iprintf("------------------------------\n");
    iprintf("VICE CITY - FIRST TEST BUILD\n");

    // Draw the map
    for (int y = 0; y < 15; y++)
    {
        iprintf("\x1b[%d;1H", y + 4);

        for (int x = 0; x < 32; x++)
        {
            if (x == 0 || x == 31 || y == 0 || y == 14)
                iprintf("#");
            else if (y == 5 || y == 10)
                iprintf(".");
            else
                iprintf(" ");
        }
    }

    iprintf("\x1b[20;1H");
    iprintf("D-PAD: MOVE CHARACTER");

    // Draw player
    iprintf("\x1b[11;16H@");

    while (1)
    {
        scanKeys();
        int keys = keysDownRepeat();

        int oldX = playerX;
        int oldY = playerY;

        if ((keys & KEY_LEFT) && playerX > 1)
            playerX--;

        if ((keys & KEY_RIGHT) && playerX < 30)
            playerX++;

        if ((keys & KEY_UP) && playerY > 1)
            playerY--;

        if ((keys & KEY_DOWN) && playerY < 13)
            playerY++;

        if (oldX != playerX || oldY != playerY)
        {
            iprintf("\x1b[%d;%dH ", oldY + 4, oldX + 1);
            iprintf("\x1b[%d;%dH@", playerY + 4, playerX + 1);
        }

        swiWaitForVBlank();
    }

    return 0;
}
