#include <nds.h>
#include <stdio.h>

int main(void)
{
    consoleDemoInit();

    int playerX = 15;
    int playerY = 10;

    while (1)
    {
        scanKeys();
        int keys = keysDownRepeat();

        if ((keys & KEY_LEFT) && playerX > 1)
            playerX--;

        if ((keys & KEY_RIGHT) && playerX < 30)
            playerX++;

        if ((keys & KEY_UP) && playerY > 4)
            playerY--;

        if ((keys & KEY_DOWN) && playerY < 21)
            playerY++;

        consoleClear();

        iprintf("GTA 6 DS EDITION\n");
        iprintf("------------------------------\n");
        iprintf("VICE CITY - FIRST TEST BUILD\n\n");

        for (int y = 0; y < 18; y++)
        {
            for (int x = 0; x < 32; x++)
            {
                if (x == playerX && y == playerY)
                    iprintf("@");
                else if (x == 0 || x == 31 || y == 0 || y == 17)
                    iprintf("#");
                else if (y == 5 || y == 12)
                    iprintf(".");
                else
                    iprintf(" ");
            }

            iprintf("\n");
        }

        iprintf("\nD-PAD: MOVE CHARACTER");

        swiWaitForVBlank();
    }

    return 0;
}
