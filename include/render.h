#ifndef RENDER_H
#define RENDER_H

#include <nds.h>
#include "player.h"

void renderInit(void);
void renderDrawTop(const Player *player);
void renderDrawBottom(const Player *player);

#endif
