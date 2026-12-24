// frz13rom.c -- what is where in \DATA\DATA00\DATA1B.DAT, the pictures of frame z13

#include "common.h"

static RomList romList_frz13rom[] = {
    { 60, 63332, 328768, NULL, 1 },
    { 63392, 62156, 328768, NULL, 1 },
    { 125548, 49767, 328768, NULL, 1 },
    { 175315, 747, 2176, NULL, 1 },
    { 176062, 8256, 37120, NULL, 1 },
    { 184318, 33959, 75072, NULL, 1 },
    { 218277, 9480, 37120, NULL, 1 },
    { 227757, 9355, 37120, NULL, 1 },
    { 237112, 5141, 17472, NULL, 1 }
};
RomFile RF_frz13rom[] = { { "\\DATA\\DATA00\\DATA1B.DAT;1", romList_frz13rom, NULL, 242253, 9, 0xFFFFFFFF } };
