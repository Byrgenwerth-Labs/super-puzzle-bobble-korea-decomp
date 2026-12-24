// frz11rom.c -- what is where in \DATA\DATA00\DATA19.DAT, the pictures of frame z11

#include "common.h"

static RomList romList_frz11rom[] = {
    { 44, 84021, 328768, NULL, 1 },
    { 84065, 73352, 328768, NULL, 1 },
    { 157417, 25160, 163968, NULL, 1 },
    { 182577, 747, 2176, NULL, 1 },
    { 183324, 5141, 17472, NULL, 1 }
};
RomFile RF_frz11rom[] = { { "\\DATA\\DATA00\\DATA19.DAT;1", romList_frz11rom, NULL, 188465, 5, 0xFFFFFFFF } };
