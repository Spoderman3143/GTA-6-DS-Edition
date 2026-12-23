
#include <nds.h>
#include <stdio.h>

#define SCREEN_W 32
#define SCREEN_H 21
#define WORLD_W 64
#define WORLD_H 48

#define GPS_W 16
#define GPS_H 12

static PrintConsole topConsole;
static PrintConsole bottomConsole;

int playerX = 8;
int playerY = 12;

int cameraX = 0;
int cameraY = 0;

char getTile(int x, int y)
{
    if (x < 0 || y < 0 || x >= WORLD_W || y >= WORLD_H)
        return '#';

    int coast = (y / 8) % 2;

    if (x >= 56 + coast) return '~';
    if (x >= 52 + coast) return '=';

    if (x % 16 == 7 || x % 16 == 8) return '.';
    if (y % 12 == 5 || y % 12 == 6) return '.';

    if ((x >= 18 && x <= 22 && y >= 15 && y <= 19) ||
        (x >= 35 && x <= 39 && y >= 28 && y <= 32))
        return 'P';

    int bx = x % 16;
    int by = y % 12;

    if ((bx >= 2 && bx <= 5) || (bx >= 10 && bx <= 13))
    {
        if ((by >= 1 && by <= 4) ||
            (by >= 7 && by <= 10))
            return '#';
    }

    return ' ';
}

int getColor(char tile)
{
    switch (tile)
    {
        case '#': return 37;
        case '.': return 33;
        case '~': return 36;
        case '=': return 33;
        case 'P': return 32;
        default: return 37;
    }
}

char getSymbol(char tile)
{
    if (tile == 'P') return '+';
    return tile;
}

void drawTile(int x, int y, char tile)
{
    iprintf("\x1b[%d;%dH\x1b[%dm%c",
        y, x, getColor(tile), getSymbol(tile));
}

void updateCamera(void)
{
    cameraX = playerX - SCREEN_W / 2;
    cameraY = playerY - SCREEN_H / 2;

    if (cameraX < 0) cameraX = 0;
    if (cameraY < 0) cameraY = 0;

    if (cameraX > WORLD_W - SCREEN_W)
        cameraX = WORLD_W - SCREEN_W;

    if (cameraY > WORLD_H - SCREEN_H)
        cameraY = WORLD_H - SCREEN_H;
}

void drawCity(void)
{
    consoleSelect(&topConsole);
    consoleClear();

    iprintf("\x1b[37mGTA 6 DS EDITION - VICE CITY");

    for (int y = 0; y < SCREEN_H; y++)
    {
        for (int x = 0; x < SCREEN_W; x++)
        {
            char tile = getTile(cameraX + x, cameraY + y);
            drawTile(x + 1, y + 2, tile);
        }
    }

    int sx = playerX - cameraX;
    int sy = playerY - cameraY;

    iprintf("\x1b[31m\x1b[%d;%dH@", sy + 2, sx + 1);
    iprintf("\x1b[37m\x1b[24;1H D-PAD: EXPLORE VICE CITY");
}

// GPS now uses the same world coordinates as the city
void drawGPS(void)
{
    consoleSelect(&bottomConsole);
    consoleClear();

    iprintf("\x1b[37mVICE CITY GPS");
    iprintf("\x1b[2;1H------------------------------");
    iprintf("\x1b[3;1H     LOCAL AREA");

    // Each GPS character represents one world tile
    int startX = playerX - GPS_W / 2;
    int startY = playerY - GPS_H / 2;

    for (int y = 0; y < GPS_H; y++)
    {
        for (int x = 0; x < GPS_W; x++)
        {
            char tile = getTile(startX + x, startY + y);
            drawTile(x + 9, y + 5, tile);
        }
    }

    // Player stays in the center of the GPS
    iprintf("\x1b[31m\x1b[%d;%dH@", GPS_H / 2 + 5, GPS_W / 2 + 9);

    iprintf("\x1b[37m");
    iprintf("\x1b[19;1H GPS: ACTIVE");
    iprintf("\x1b[20;1H LOCATION: VICE CITY");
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

    updateCamera();
    drawCity();
    drawGPS();

    while (1)
    {
        scanKeys();
        int keys = keysDownRepeat();

        int oldX = playerX;
        int oldY = playerY;

        int newX = playerX;
        int newY = playerY;

        if ((keys & KEY_LEFT) && playerX > 1) newX--;
        if ((keys & KEY_RIGHT) && playerX < WORLD_W - 2) newX++;
        if ((keys & KEY_UP) && playerY > 1) newY--;
        if ((keys & KEY_DOWN) && playerY < WORLD_H - 2) newY++;

        char destination = getTile(newX, newY);

        if (destination != '#' && destination != '~')
        {
            if (newX != oldX || newY != oldY)
            {
                playerX = newX;
                playerY = newY;

                updateCamera();
                drawCity();
                drawGPS();
            }
        }

        swiWaitForVBlank();
    }

    return 0;
}
