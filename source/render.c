#include <nds.h>
#include "render.h"
#include "map.h"

#define TILE_COUNT 7
#define TILE_SIZE 64

static int mainBg;
static int bottomBg;

static int oldPlayerX = -1;
static int oldPlayerY = -1;

static u16 *mainMap;
static u16 *bottomMap;

static int mainMapPosition(int x, int y)
{
    int block = (x / 32) + (y / 32) * 2;
    int position = (y % 32) * 32 + (x % 32);

    return block * 1024 + position;
}

static void createTiles(void)
{
    u8 *mainTiles = (u8 *)BG_TILE_RAM(0);
    u8 *subTiles = (u8 *)BG_TILE_RAM_SUB(0);

    for (int tile = 0; tile < TILE_COUNT; tile++)
    {
        for (int i = 0; i < TILE_SIZE; i++)
        {
            mainTiles[tile * TILE_SIZE + i] = tile + 1;
            subTiles[tile * TILE_SIZE + i] = tile + 1;
        }
    }

    BG_PALETTE[1] = RGB15(3, 12, 23);
    BG_PALETTE[2] = RGB15(31, 25, 13);
    BG_PALETTE[3] = RGB15(9, 9, 10);
    BG_PALETTE[4] = RGB15(20, 20, 20);
    BG_PALETTE[5] = RGB15(17, 9, 15);
    BG_PALETTE[6] = RGB15(4, 20, 8);
    BG_PALETTE[7] = RGB15(31, 3, 3);

    for (int i = 0; i < TILE_COUNT + 1; i++)
        BG_PALETTE_SUB[i] = BG_PALETTE[i];
}

static int getTileIndex(int x, int y)
{
    return (int)mapGetTile(x, y);
}

static void setMainTile(int x, int y, int tile)
{
    if (x < 0 || y < 0 ||
        x >= MAP_WIDTH || y >= MAP_HEIGHT)
        return;

    mainMap[mainMapPosition(x, y)] = tile;
}

void renderInit(void)
{
    videoSetMode(MODE_0_2D);
    videoSetModeSub(MODE_0_2D);

    lcdMainOnTop();

    vramSetBankA(VRAM_A_MAIN_BG);
    vramSetBankC(VRAM_C_SUB_BG);

    mainBg = bgInit(
        3,
        BgType_Text8bpp,
        BgSize_T_512x512,
        31,
        0
    );

    bottomBg = bgInitSub(
        3,
        BgType_Text8bpp,
        BgSize_T_256x256,
        31,
        0
    );

    mainMap = (u16 *)BG_MAP_RAM(31);
    bottomMap = (u16 *)BG_MAP_RAM_SUB(31);

    createTiles();

    for (int y = 0; y < MAP_HEIGHT; y++)
    {
        for (int x = 0; x < MAP_WIDTH; x++)
        {
            setMainTile(x, y, getTileIndex(x, y));
        }
    }

    bgSetPriority(mainBg, 0);
    bgSetPriority(bottomBg, 0);
}

void renderDrawTop(const Player *player)
{
    if (oldPlayerX >= 0 && oldPlayerY >= 0)
    {
        setMainTile(
            oldPlayerX,
            oldPlayerY,
            getTileIndex(oldPlayerX, oldPlayerY)
        );
    }

    setMainTile(player->x, player->y, 6);

    oldPlayerX = player->x;
    oldPlayerY = player->y;

    int scrollX = player->x * 8 - 128;
    int scrollY = player->y * 8 - 96;

    if (scrollX < 0) scrollX = 0;
    if (scrollY < 0) scrollY = 0;

    if (scrollX > MAP_WIDTH * 8 - 256)
        scrollX = MAP_WIDTH * 8 - 256;

    if (scrollY > MAP_HEIGHT * 8 - 192)
        scrollY = MAP_HEIGHT * 8 - 192;

    bgSetScroll(mainBg, scrollX, scrollY);
}

void renderDrawBottom(const Player *player)
{
    int startX = player->x - 16;
    int startY = player->y - 12;

    for (int y = 0; y < 24; y++)
    {
        for (int x = 0; x < 32; x++)
        {
            int worldX = startX + x * 2;
            int worldY = startY + y * 2;

            int tile = getTileIndex(worldX, worldY);

            if (x == 16 && y == 12)
                tile = 6;

            bottomMap[y * 32 + x] = tile;
        }
    }

    bgSetScroll(bottomBg, 0, 0);
}
