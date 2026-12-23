#ifndef PLAYER_H
#define PLAYER_H

typedef struct {
    int x;
    int y;
} Player;

void playerInit(Player *player);
int playerUpdate(Player *player, unsigned int keys);

#endif
