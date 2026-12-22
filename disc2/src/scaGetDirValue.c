/* identical to func_8005057C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* Returns the X/Z extent of an SCA entry by direction index */ s32 scaGetDirValue(s32 dir, s16 *pEntry) {
    switch (dir) {
        case 0:
            return pEntry[0] + ((u16 *)pEntry)[2];
        case 1:
            return pEntry[1];
        case 2:
            return pEntry[0];
        case 3:
            return pEntry[1] + ((u16 *)pEntry)[3];
    }
}
