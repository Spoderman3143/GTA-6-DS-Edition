
#include <nds.h>
#include <stdio.h>

static PrintConsole topConsole;
static PrintConsole bottomConsole;

// Returns the correct character for the top-screen map.
char getTopTile(int x, int y)
{
    if (x == 0 || x == 31 || y == 0 || y == 14)
        return '#';

    if (y == 5 || y == 10)
        return '.';

    return ' ';
}

// Draws the top-screen tile underneath the player.
void drawTopTile(int x, int y)
{
    consoleSelect(&topConsole);
    iprintf("\x1b[%d;%dH%c", y + 5, x + 1, getTopTile(x, y));
}

// Keeps the bottom-screen player marker inside the border.
int getMapX(int x)
{
    return 10 + (x * 13) / 30;
}

int getMapY(int y)
{
    return 8 + ((y - 1) * 5) / 12;
}

int main(void)
{
    videoSetMode(MODE_0_2D);
    videoSetModeSub(MODE_0_2D);

    lcdMainOnTop();

    vramSetBankA(VRAM_A_MAIN_BG);
    vramSetBankC(VRAM_C_SUB_BG);

    consoleInit(&topConsole, 0, BgType_Text4bpp,
                BgSize_T_256x256, 31, 0, true, true);

    consoleInit(&bottomConsole, 0, BgType_Text4bpp,
                BgSize_T_256x256, 22, 3, false, true);

    int playerX = 15;
    int playerY = 7;

    // TOP SCREEN
    consoleSelect(&topConsole);
    consoleClear();

    iprintf("GTA 6 DS EDITION\n");
    iprintf("------------------------------\n");
    iprintf("VICE CITY\n");

    for (int y = 0; y < 15; y++)
    {
        iprintf("\x1b[%d;1H", y + 5);

        for (int x = 0; x < 32; x++)
            iprintf("%c", getTopTile(x, y));
    }

    iprintf("\x1b[22;1H D-PAD: MOVE");
    iprintf("\x1b[%d;%dH@", playerY + 5, playerX + 1);

    // BOTTOM SCREEN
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

    int mapX = getMapX(playerX);
    int mapY = getMapY(playerY);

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
            // Restore the correct tile on the top screen.
            drawTopTile(oldX, oldY);

            // Draw the player in the new position.
            consoleSelect(&topConsole);
            iprintf("\x1b[%d;%dH@", playerY + 5, playerX + 1);

            // Update the GPS marker.
            int oldMapX = getMapX(oldX);
            int oldMapY = getMapY(oldY);

            int newMapX = getMapX(playerX);
            int newMapY = getMapY(playerY);

            consoleSelect(&bottomConsole);
            iprintf("\x1b[%d;%dH.", oldMapY, oldMapX + 1);
            iprintf("\x1b[%d;%dH@", newMapY, newMapX + 1);
        }

        swiWaitForVBlank();
    }

    return 0;
}
