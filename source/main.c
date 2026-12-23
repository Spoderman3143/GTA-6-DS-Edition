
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

int cameraX = 0;
int cameraY = 0;

char getTile(int x, int y)
{
    if (x < 0 || y < 0 || x >= WORLD_W || y >= WORLD_H)
        return '#';

    // A slightly uneven coastline
    int coast = (y / 8) % 2;

    if (x >= 56 + coast)
        return '~';

    if (x >= 52 + coast)
        return '=';

    // Main roads
    if (x % 16 == 7 || x % 16 == 8)
        return '.';

    if (y % 12 == 5 || y % 12 == 6)
        return '.';

    // Parks
    if ((x >= 18 && x <= 22 && y >= 15 && y <= 19) ||
        (x >= 35 && x <= 39 && y >= 28 && y <= 32))
        return 'P';

    int bx = x % 16;
    int by = y % 12;

    // Building blocks with gaps and alleys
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
    if (tile == ' ') return ' ';
    return tile;
}

void drawTile(int x, int y, char tile)
{
    iprintf("\x1b[%d;%dH\x1b[%dm%c",
        y, x, getColor(tile), getSymbol(tile));
}

void updateCamera(void)
{
    int screenX = playerX - cameraX;
    int screenY = playerY - cameraY;

    if (screenX < 4 && cameraX > 0)
        cameraX = playerX - 4;

    if (screenX > 27 && cameraX < WORLD_W - SCREEN_W)
        cameraX = playerX - 27;

    if (screenY < 3 && cameraY > 0)
        cameraY = playerY - 3;

    if (screenY > 17 && cameraY < WORLD_H - SCREEN_H)
        cameraY = playerY - 17;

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

    iprintf("\x1b[37m\x1b[1;1HGTA 6 DS EDITION - VICE CITY");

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

// Build a more accurate GPS tile by checking an entire 4x4 area
char getGPSTile(int gx, int gy)
{
    int roads = 0;
    int water = 0;
    int beach = 0;
    int parks = 0;
    int buildings = 0;

    for (int y = 0; y < 4; y++)
    {
        for (int x = 0; x < 4; x++)
        {
            char tile = getTile(gx * 4 + x, gy * 4 + y);

            if (tile == '.') roads++;
            if (tile == '~') water++;
            if (tile == '=') beach++;
            if (tile == 'P') parks++;
            if (tile == '#') buildings++;
        }
    }

    if (water >= 8) return '~';
    if (beach >= 6) return '=';
    if (roads >= 4) return '.';
    if (parks >= 4) return 'P';
    if (buildings > 0) return '#';

    return ' ';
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
        for (int x = 0; x < 16; x++)
        {
            char tile = getGPSTile(x, y);
            drawTile(x + 8, y + 4, tile);
        }
    }

    iprintf("\x1b[18;1H GPS: ACTIVE");
    iprintf("\x1b[19;1H LOCATION: VICE CITY");

    iprintf("\x1b[31m\x1b[%d;%dH@",
        playerY / 4 + 4, playerX / 4 + 8);

    iprintf("\x1b[37m");
}

void updateGPS(int oldX, int oldY)
{
    int oldGX = oldX / 4;
    int oldGY = oldY / 4;

    int newGX = playerX / 4;
    int newGY = playerY / 4;

    if (oldGX == newGX && oldGY == newGY)
        return;

    consoleSelect(&bottomConsole);

    char oldTile = getGPSTile(oldGX, oldGY);

    drawTile(oldGX + 8, oldGY + 4, oldTile);

    iprintf("\x1b[31m\x1b[%d;%dH@",
        newGY + 4, newGX + 8);

    iprintf("\x1b[37m");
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

    consoleSelect(&topConsole);
    consoleClear();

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

                int oldCameraX = cameraX;
                int oldCameraY = cameraY;

                updateCamera();

                if (cameraX != oldCameraX || cameraY != oldCameraY)
                {
                    drawCity();
                }
                else
                {
                    consoleSelect(&topConsole);

                    drawTile(oldX - cameraX + 1,
                             oldY - cameraY + 2,
                             getTile(oldX, oldY));

                    iprintf("\x1b[31m\x1b[%d;%dH@",
                        playerY - cameraY + 2,
                        playerX - cameraX + 1);

                    iprintf("\x1b[37m");
                }

                updateGPS(oldX, oldY);
            }
        }

        swiWaitForVBlank();
    }

    return 0;
}
