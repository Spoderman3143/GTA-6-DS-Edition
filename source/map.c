#include "map.h"

void mapInit(void)
{
    // The city map is generated automatically.
}

TileType mapGetTile(int x, int y)
{
    if (x < 0 || y < 0 ||
        x >= MAP_WIDTH || y >= MAP_HEIGHT)
        return TILE_WATER;

    if (x == 0 || y == 0 ||
        x == MAP_WIDTH - 1 ||
        y == MAP_HEIGHT - 1)
        return TILE_WATER;

    if (x == 1 || y == 1 ||
        x == MAP_WIDTH - 2 ||
        y == MAP_HEIGHT - 2)
        return TILE_BEACH;

    if (x % 12 == 0 || y % 10 == 0)
        return TILE_ROAD;

    if (x % 6 == 2 || y % 6 == 2)
        return TILE_SIDEWALK;

    if (x >= 18 && x <= 27 &&
        y >= 15 && y <= 24)
        return TILE_PARK;

    return TILE_BUILDING;
}

int mapIsWalkable(int x, int y)
{
    TileType tile = mapGetTile(x, y);

    return tile == TILE_ROAD ||
           tile == TILE_SIDEWALK ||
           tile == TILE_PARK ||
           tile == TILE_BEACH;
}

char mapGetSymbol(int x, int y)
{
    switch (mapGetTile(x, y))
    {
        case TILE_WATER:    return '~';
        case TILE_BEACH:    return '.';
        case TILE_ROAD:     return '=';
        case TILE_SIDEWALK: return ':';
        case TILE_BUILDING: return '#';
        case TILE_PARK:     return '"';
        default:            return '?';
    }
}
