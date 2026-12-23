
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
        consoleSetCursorPosition(0, y + 4);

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

    iprintf("\n");
    iprintf("D-PAD: MOVE CHARACTER");

    // Draw the player
    consoleSetCursorPosition(playerX, playerY + 4);
    iprintf("@");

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

        // Only update the screen when the player moves
        if (oldX != playerX || oldY != playerY)
        {
            consoleSetCursorPosition(oldX, oldY + 4);
            iprintf(" ");

            consoleSetCursorPosition(playerX, playerY + 4);
            iprintf("@");
        }

        swiWaitForVBlank();
    }

    return 0;
}
