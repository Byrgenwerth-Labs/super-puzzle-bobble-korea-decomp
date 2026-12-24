// ed0brom.c -- what is where in \DATA\DATA04\DATA1A.DAT, the pictures of ending b

#include "common.h"

static RomList romList_ed0brom[] = {
    { 32, 120787, 130880, NULL, 1 },
    { 120819, 538, 1216, NULL, 1 }
};
RomFile RF_ed0brom[] = { { "\\DATA\\DATA04\\DATA1A.DAT;1", romList_ed0brom, NULL, 121357, 2, 0xFFFFFFFF } };
