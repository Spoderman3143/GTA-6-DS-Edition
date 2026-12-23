
#include <nds.h>
#include <stdio.h>

#define SCREEN_W 32
#define SCREEN_H 21
#define WORLD_W 64
#define WORLD_H 48

static PrintConsole topConsole;
static PrintConsole bottomConsole;

int playerX = 8;
int playerY = 12;

char getTile(int x, int y)
{
    if (x < 0 || y < 0 || x >= WORLD_W || y >= WORLD_H)
        return '#';

    if (x >= 54)
        return '~';

    if (x >= 51)
        return '=';

    if (x % 16 == 7 || x % 16 == 8)
        return '.';

    if (y % 12 == 5 || y % 12 == 6)
        return '.';

    if ((x >= 18 && x <= 22 && y >= 15 && y <= 19) ||
        (x >= 35 && x <= 39 && y >= 28 && y <= 32))
        return 'P';

    return '#';
}

// Pick a color for each type of terrain
int getTileColor(char tile)
{
    switch (tile)
    {
        case '#': return 37; // Buildings: white/gray
        case '.': return 33; // Roads: yellow
        case '~': return 36; // Water: cyan
        case '=': return 33; // Beach: yellow
        case 'P': return 32; // Parks: green
        default: return 37;
    }
}

char displayTile(char tile)
{
    if (tile == 'P') return '+';
    return tile;
}

void drawColoredTile(char tile)
{
    iprintf("\x1b[%dm%c", getTileColor(tile), displayTile(tile));
}

int getCameraX(void)
{
    int camera = playerX - SCREEN_W / 2;

    if (camera < 0) camera = 0;
    if (camera > WORLD_W - SCREEN_W)
        camera = WORLD_W - SCREEN_W;

    return camera;
}

int getCameraY(void)
{
    int camera = playerY - SCREEN_H / 2;

    if (camera < 0) camera = 0;
    if (camera > WORLD_H - SCREEN_H)
        camera = WORLD_H - SCREEN_H;

    return camera;
}

void drawCity(void)
{
    int cameraX = getCameraX();
    int cameraY = getCameraY();

    consoleSelect(&topConsole);
    consoleClear();

    iprintf("\x1b[37mGTA 6 DS EDITION - VICE CITY");

    for (int y = 0; y < SCREEN_H; y++)
    {
        iprintf("\x1b[%d;1H", y + 2);

        for (int x = 0; x < SCREEN_W; x++)
        {
            char tile = getTile(cameraX + x, cameraY + y);
            drawColoredTile(tile);
        }
    }

    int screenX = playerX - cameraX;
    int screenY = playerY - cameraY;

    iprintf("\x1b[31m");
    iprintf("\x1b[%d;%dH@", screenY + 2, screenX + 1);

    iprintf("\x1b[37m");
    iprintf("\x1b[24;1H D-PAD: EXPLORE VICE CITY");
}

void drawGPS(void)
{
    consoleSelect(&bottomConsole);
    consoleClear();

    iprintf("\x1b[37mVICE CITY GPS");
    iprintf("\x1b[2;1H------------------------------");
    iprintf("\x1b[3;1H YOUR LOCATION");

    for (int y = 0; y < 12; y++)
    {
        iprintf("\x1b[%d;8H", y + 4);

        for (int x = 0; x < 16; x++)
        {
            char tile = getTile(x * 4 + 2, y * 4 + 2);
            drawColoredTile(tile);
        }
    }

    int gpsX = playerX / 4;
    int gpsY = playerY / 4;

    iprintf("\x1b[31m");
    iprintf("\x1b[%d;%dH@", gpsY + 4, gpsX + 8);

    iprintf("\x1b[37m");
    iprintf("\x1b[18;1H GPS: ACTIVE");
    iprintf("\x1b[19;1H LOCATION: VICE CITY");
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

    drawCity();
    drawGPS();

    while (1)
    {
        scanKeys();
        int keys = keysDownRepeat();

        int newX = playerX;
        int newY = playerY;

        if ((keys & KEY_LEFT) && playerX > 1)
            newX--;

        if ((keys & KEY_RIGHT) && playerX < WORLD_W - 2)
            newX++;

        if ((keys & KEY_UP) && playerY > 1)
            newY--;

        if ((keys & KEY_DOWN) && playerY < WORLD_H - 2)
            newY++;

        char destination = getTile(newX, newY);

        if (destination != '#' && destination != '~')
        {
            if (newX != playerX || newY != playerY)
            {
                playerX = newX;
                playerY = newY;

                drawCity();
                drawGPS();
            }
        }

        swiWaitForVBlank();
    }

    return 0;
}
