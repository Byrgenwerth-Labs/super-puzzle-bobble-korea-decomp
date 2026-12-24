// rxrom.c -- what is where in \DATA\DATA00\DATA00.DAT, the pictures that the whole game shares, such as the fonts

#include "common.h"

static RomList romList_rxrom[] = {
    { 68, 14187, 27712, NULL, 1 },
    { 14255, 1502, 3728, NULL, 1 },
    { 15757, 4556, 9792, NULL, 1 },
    { 20313, 362, 720, NULL, 1 },
    { 20675, 8440, 17472, NULL, 1 },
    { 29115, 6034, 10304, NULL, 1 },
    { 35149, 2833, 4736, NULL, 1 },
    { 37982, 3116, 16128, NULL, 1 },
    { 41098, 43319, 328768, NULL, 1 },
    { 84417, 34305, 163968, NULL, 1 },
    { 118722, 479, 576, NULL, 1 }
};
RomFile RF_rxrom[] = { { "\\DATA\\DATA00\\DATA00.DAT;1", romList_rxrom, NULL, 119201, 11, 0xFFFFFFFF } };
