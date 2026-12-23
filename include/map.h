#ifndef MAP_H
#define MAP_H

#define MAP_WIDTH 64
#define MAP_HEIGHT 48

typedef enum {
    TILE_WATER,
    TILE_BEACH,
    TILE_ROAD,
    TILE_SIDEWALK,
    TILE_BUILDING,
    TILE_PARK
} TileType;

void mapInit(void);
TileType mapGetTile(int x, int y);
int mapIsWalkable(int x, int y);
char mapGetSymbol(int x, int y);

#endif
