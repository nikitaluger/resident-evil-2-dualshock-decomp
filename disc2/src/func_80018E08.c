/* identical to func_80018E08 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct S18_Mid {
    s32 off;
    u8 count;
} S18_Mid;
typedef struct S18_Top {
    u8 pad[0x60];
    S18_Mid *mid;
} S18_Top;
typedef struct S18_Hit {
    u32 flags;
    s32 unk4;
} S18_Hit;
typedef struct S18_Inner {
    s32 flags;
    u8 pad[0x190 - 4];
    void *f190;
    void *f194;
} S18_Inner;
typedef struct S18_G {
    s32 f0;
    u8 pad4[0x60];
    s32 f64;
    u8 pad68[0x214 - 0x68];
    void *f214;
    void *f218;
    u8 pad21C[0x2A4 - 0x21C];
    S18_Inner *arr[64];
    u8 padArr[0x4CB4 - (0x2A4 + 64 * 4)];
    s16 mode;
} S18_G;
extern S18_Top *D_800CE2DC;
extern S18_G D_800CFB2C;

void func_80018E08(void) {
    S18_Mid *mid;
    s32 *pEntry;
    s32 *pEntry2;
    S18_Hit *hit;
    u32 flags;
    void **pG214;
    u8 count;
    u8 idx;
    S18_Inner *inner;
    S18_G *g;
    S18_Inner **pArr;

    mid = D_800CE2DC->mid;
    idx = 0;
    if (mid != NULL) {
        g = &D_800CFB2C;
        pG214 = &g->f214;
        pArr = g->arr;
        count = mid->count;
        pEntry = (s32 *)((u8 *)mid + mid->off);
        pEntry2 = pEntry + 1;
        do {
            hit = (S18_Hit *)((u8 *)mid + *pEntry);
            flags = hit->flags;
            if (g->f0 & 0x01000000) {
                switch (g->mode) {
                case 0:
                case 3:
                    if (flags & 1) {
                        *pG214 = (u8 *)hit + 4;
                        pG214[1] = (u8 *)mid + *pEntry2;
                    }
                    break;
                case 1:
                case 2:
                    if (flags & 2) {
                        g->f214 = (u8 *)hit + 4;
                        g->f218 = (u8 *)mid + *pEntry2;
                    }
                    break;
                default:
                    break;
                }
                idx++;
                flags >>= 1;
            } else if (g->f64 & 0x02000000) {
                if ((s32)flags < 0) {
                    g->f214 = (u8 *)hit + 4;
                    g->f218 = (u8 *)mid + *pEntry2;
                }
            } else {
                if (flags & 1) {
                    g->f214 = (u8 *)hit + 4;
                    g->f218 = (u8 *)mid + *pEntry2;
                }
            }
            flags >>= 1;
            if (flags != 0) {
                do {
                    if (flags & 1) {
                        inner = pArr[idx];
                        if (inner->flags & 1) {
                            inner->f190 = (u8 *)hit + 4;
                            pArr[idx]->f194 = (u8 *)mid + *pEntry2;
                        }
                    }
                    flags >>= 1;
                    idx++;
                } while (flags != 0);
            }
            pEntry2 += 2;
            pEntry += 2;
            idx = 0;
        } while (--count != 0);
    }
}
