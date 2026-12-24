// malc.c -- a heap within one block of memory. Nothing in the game uses it

#include "common.h"

/*
================
setMemoryLeakChkArea

Empty in the release.
================
*/
inline void setMemoryLeakChkArea(MalcInfo *info)
{
}

/*
================
chkMemoryLeak

Empty in the release.
================
*/
inline void chkMemoryLeak(MalcSys *sys)
{
}

/*
================
initMalc
================
*/
int initMalc(MalcSys *sys, void *target, size_t size)
{
    MalcInfo *info;

    info = sys->malcInfo = target;

    info->blockSize = ((size + 15) & 0xFFFFFFF0) - 160;

    info->nextInfo = NULL;
    info->usedFlg = 0;

    return 1;
}

/*
================
listPrint

Goes through the list; the printing is gone.
================
*/
static void listPrint(MalcSys *sys)
{
    MalcInfo *info;

    info = sys->malcInfo;
    while (1) {
        info = info->nextInfo;
        if (!info) {
            break;
        }
    }
}

/*
================
getAlighmentMalc

Takes size bytes, aligned to 2 to the power of alBit, from the end of the first block that is large enough. The word
before them points to the block's head.
================
*/
void *getAlighmentMalc(MalcSys *sys, size_t size, size_t alBit)
{
    MalcInfo *info;
    MalcInfo *next;
    MalcInfo *write;
    BYTE *p;
    u_int alMask;
    int tmp;

    chkMemoryLeak(sys);

    alMask = (unsigned int) -1 >> (32 - alBit);

    size = (size + alMask) & ~alMask;

    listPrint(sys);

    info = sys->malcInfo;
    while (1) {
        if (!info) {
            return NULL;
        }

        if (info->usedFlg == 1) {
            info = info->nextInfo;
            continue;
        }
        tmp = alMask + 1 + (((int) info + info->blockSize) & alMask) + 32;

        if (info->blockSize < size + tmp + 32) {
            tmp = (int) (info + 1);
            tmp = (tmp + alMask) & ~alMask;
            tmp = (int) (tmp - (int) (info + 1));

            if (info->blockSize >= size + tmp) {
                info->usedFlg = 1;
                p = (BYTE *) info;
                write = info;
                break;
            }

            info = info->nextInfo;
            continue;
        }
        next = (MalcInfo *) ((int) (info + 1) + (info->blockSize - (size + tmp + 32)));

        next->blockSize = size + tmp;
        next->usedFlg = 1;

        info->blockSize = info->blockSize - (size + tmp + 32);

        next->nextInfo = info->nextInfo;
        info->nextInfo = next;
        next->lastInfo = info;
        if (next->nextInfo) {
            next->nextInfo->lastInfo = next;
        }
        p = (BYTE *) next;
        write = next;

        tmp = 0;
        break;
    }

    setMemoryLeakChkArea((MalcInfo *) p);

    p = &p[tmp + 32];
    *(int *) (p - 4) = (int) write;

    return p;
}

/*
================
addNextFreeBlock

Joins a free block with the next one, if that is free, too.
================
*/
static int addNextFreeBlock(MalcInfo *info)
{
    if (info->usedFlg == 1) {
        return 0;
    }
    if (info->nextInfo && info->nextInfo->usedFlg == 0) {
        info->blockSize = info->blockSize + (info->nextInfo->blockSize + 32);

        info->nextInfo = info->nextInfo->nextInfo;

        return 1;
    } else {
        return 0;
    }
}

/*
================
freeMalc

malcMem comes from getAlighmentMalc.
================
*/
int freeMalc(MalcSys *sys, void *malcMem)
{
    MalcInfo *info;    // unused in the original as well
    MalcInfo *now;
    MalcInfo *last;

    chkMemoryLeak(sys);

    now = *((MalcInfo **) malcMem - 1);

    last = now->lastInfo;

    now->usedFlg = 0;

    addNextFreeBlock(now);
    if (last) {
        addNextFreeBlock(last);
    }

    listPrint(sys);

    return 1;
}

/*
================
drawMalcStatus
================
*/
void drawMalcStatus(MalcSys *sys, MalcStatus *ms)
{
    MalcInfo *info;

    chkMemoryLeak(sys);

    info = sys->malcInfo;

    ms->free = 0;
    ms->used = 0;
    ms->maxFree = 0;
    ms->maxUsed = 0;
    ms->freeBlock = 0;
    ms->usedBlock = 0;

    while (1) {
        if (info->usedFlg == 0) {
            ms->free += info->blockSize;
            if (ms->maxFree < info->blockSize) {
                ms->maxFree = info->blockSize;
            }
            ms->freeBlock++;
            ms->used += 32;
        } else {
            ms->used += info->blockSize;
            if (ms->maxUsed < info->blockSize) {
                ms->maxUsed = info->blockSize;
            }
            ms->usedBlock++;
            ms->used += 32;
        }

        info = info->nextInfo;
        if (!info) {
            break;
        }
    }
}

/*
================
searchMalcUsed

The next used block after np, or the first one.
================
*/
void *searchMalcUsed(MalcSys *sys, void *np)
{
    MalcInfo *info;

    chkMemoryLeak(sys);

    if (!np) {
        info = sys->malcInfo;
    } else {
        info = (MalcInfo *) ((int) np - 32);

        info = info->nextInfo;
    }

    while (1) {
        if (!info) {
            break;
        }
        if (info->usedFlg == 1) {
            return info + 1;
        }
        info = info->nextInfo;
    }

    return NULL;
}
