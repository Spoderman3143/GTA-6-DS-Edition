
#include <nds.h>
#include <stdio.h>

#define MAP_WIDTH 32
#define MAP_HEIGHT 24

static PrintConsole topConsole;
static PrintConsole bottomConsole;

int playerX = 15;
int playerY = 12;

// Vice City map tiles
// # = buildings
// . = roads
// ~ = water
// = = beach
// P = parks
const char *cityMap[MAP_HEIGHT] = {
    "################################",
    "#....#...........#.............#",
    "#....#...........#.............#",
    "#....#....P......#.......~~~~~~#",
    "#....#...........#.......~~~~~~#",
    "#....########.####.......~~~~~~#",
    "#..............##........~~~~~~#",
    "#..P...........##........~~~~~~#",
    "#..............##........~~~~~~#",
    "########.########........~~~~~~#",
    "#...............#........~~~~~~#",
    "#...............#........~~~~~~#",
    "#....P..........#........~~~~~~#",
    "#...............#........~~~~~~#",
    "#...............########.#######",
    "#...............=..............#",
    "#...............=..............#",
    "#...............=....P.........#",
    "#...............=..............#",
    "#...............=..............#",
    "#...............=..............#",
    "#...............=..............#",
    "#..............................#",
    "################################"
};

// Convert a map tile into a display character
char getTile(int x, int y)
{
    char tile = cityMap[y][x];

    if (tile == '#') return '#';
    if (tile == '.') return '.';
    if (tile == '~') return '~';
    if (tile == '=') return '=';
    if (tile == 'P') return '+';

    return ' ';
}

// Draw the full city map on the top screen
void drawCity(void)
{
    consoleSelect(&topConsole);
    consoleClear();

    iprintf("GTA 6 DS EDITION - VICE CITY\n");

    for (int y = 0; y < MAP_HEIGHT; y++)
    {
        iprintf("\x1b[%d;1H", y + 2);

        for (int x = 0; x < MAP_WIDTH; x++)
            iprintf("%c", getTile(x, y));
    }

    iprintf("\x1b[24;1H D-PAD: EXPLORE");
    iprintf("\x1b[%d;%dH@", playerY + 2, playerX + 1);
}

// Draw the GPS map on the bottom screen
void drawGPS(void)
{
    consoleSelect(&bottomConsole);
    consoleClear();

    iprintf("VICE CITY GPS\n");
    iprintf("------------------------------\n");

    for (int y = 0; y < MAP_HEIGHT; y += 2)
    {
        iprintf("\x1b[%d;1H", (y / 2) + 4);

        for (int x = 0; x < MAP_WIDTH; x += 2)
        {
            char tile = cityMap[y][x];

            if (tile == '#') iprintf("#");
            else if (tile == '~') iprintf("~");
            else if (tile == '=') iprintf("=");
            else if (tile == 'P') iprintf("+");
            else iprintf(".");
        }
    }

    iprintf("\x1b[19;1H GPS: ACTIVE");
    iprintf("\x1b[20;1H LOCATION: VICE CITY");

    iprintf("\x1b[%d;%dH@", (playerY / 2) + 4, (playerX / 2) + 1);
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

        if ((keys & KEY_LEFT) && playerX > 1) newX--;
        if ((keys & KEY_RIGHT) && playerX < MAP_WIDTH - 2) newX++;
        if ((keys & KEY_UP) && playerY > 1) newY--;
        if ((keys & KEY_DOWN) && playerY < MAP_HEIGHT - 2) newY++;

        // Don't allow walking through buildings or water
        if (cityMap[newY][newX] != '#' &&
            cityMap[newY][newX] != '~')
        {
            playerX = newX;
            playerY = newY;

            drawCity();
            drawGPS();
        }

        swiWaitForVBlank();
    }

    return 0;
}
