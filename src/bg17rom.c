// bg17rom.c -- what is where in \DATA\DATA02\DATA11.DAT, the pictures of background 17

#include "common.h"

static RomList romList_bg17rom[] = {
    { 32, 75705, 328768, NULL, 1 },
    { 75737, 3309, 4000, NULL, 1 }
};
RomFile RF_bg17rom[] = { { "\\DATA\\DATA02\\DATA11.DAT;1", romList_bg17rom, NULL, 79046, 2, 0xFFFFFFFF } };
