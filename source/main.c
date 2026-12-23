
#include <nds.h>
#include <stdio.h>

int main(void)
{
    static PrintConsole topConsole;
    static PrintConsole bottomConsole;

    // Initialize both display engines
    videoSetMode(MODE_0_2D);
    videoSetModeSub(MODE_0_2D);

    vramSetBankA(VRAM_A_MAIN_BG);
    vramSetBankC(VRAM_C_SUB_BG);

    // Top screen
    consoleInit(&topConsole, 0, BgType_Text4bpp,
                BgSize_T_256x256, 31, 0, true, true);

    // Bottom screen
    consoleInit(&bottomConsole, 0, BgType_Text4bpp,
                BgSize_T_256x256, 22, 3, false, true);

    int playerX = 15;
    int playerY = 7;

    // TOP SCREEN: GAMEPLAY
    consoleSelect(&topConsole);
    consoleClear();

    iprintf("GTA 6 DS EDITION\n");
    iprintf("------------------------------\n");
    iprintf("VICE CITY\n");

    for (int y = 0; y < 15; y++)
    {
        iprintf("\x1b[%d;1H", y + 5);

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

    iprintf("\x1b[22;1H D-PAD: MOVE");
    iprintf("\x1b[12;17H@");

    // BOTTOM SCREEN: GPS
    consoleSelect(&bottomConsole);
    consoleClear();

    iprintf("VICE CITY GPS\n");
    iprintf("------------------------------\n\n");
    iprintf("      YOUR LOCATION\n\n");

    for (int y = 0; y < 8; y++)
    {
        iprintf("\x1b[%d;9H", y + 7);

        for (int x = 0; x < 16; x++)
        {
            if (x == 0 || x == 15 || y == 0 || y == 7)
                iprintf("#");
            else
                iprintf(".");
        }
    }

    iprintf("\x1b[17;1H GPS: ACTIVE");

    int mapX = 8 + playerX / 2;
    int mapY = 7 + playerY / 2;

    iprintf("\x1b[%d;%dH@", mapY, mapX + 1);

    // GAME LOOP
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
            consoleSelect(&topConsole);
            iprintf("\x1b[%d;%dH ", oldY + 5, oldX + 1);
            iprintf("\x1b[%d;%dH@", playerY + 5, playerX + 1);

            consoleSelect(&bottomConsole);

            int oldMapX = 8 + oldX / 2;
            int oldMapY = 7 + oldY / 2;

            int newMapX = 8 + playerX / 2;
            int newMapY = 7 + playerY / 2;

            iprintf("\x1b[%d;%dH.", oldMapY, oldMapX + 1);
            iprintf("\x1b[%d;%dH@", newMapY, newMapX + 1);
        }

        swiWaitForVBlank();
    }

    return 0;
}
