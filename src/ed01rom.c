// ed01rom.c -- what is where in \DATA\DATA04\DATA10.DAT, the pictures of ending 1

#include "common.h"

static RomList romList_ed01rom[] = {
    { 32, 23982, 92288, NULL, 1 },
    { 24014, 538, 1216, NULL, 1 }
};
RomFile RF_ed01rom[] = { { "\\DATA\\DATA04\\DATA10.DAT;1", romList_ed01rom, NULL, 24552, 2, 0xFFFFFFFF } };
