/* identical to func_80042144 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* cleaned from m2c draft */
extern u8 D_800CC1A0[];
extern u8 D_800CFBAB;

typedef struct Entity {
    /* 0x000 */ s32 flags;
    /* 0x004 */ u8 pad04[0x34];
    /* 0x038 */ s32 x;
    /* 0x03C */ u8 pad3C[4];
    /* 0x040 */ s32 z;
    /* 0x044 */ u8 pad44[0x40];
    /* 0x084 */ s32 unk84;
    /* 0x088 */ u8 pad88[4];
    /* 0x08C */ s32 unk8C;
    /* 0x090 */ u8 pad90[0x7E];
    /* 0x10E */ u16 unk10E;
    /* 0x110 */ u8 pad110[0x46];
    /* 0x156 */ s16 unk156;
    /* 0x158 */ u8 pad158[0x40];
    /* 0x198 */ s32 unk198;
    /* 0x19C */ u8 pad19C[0x18];
    /* 0x1B4 */ struct Entity *unk1B4;
    /* 0x1B8 */ u8 pad1B8[9];
    /* 0x1C1 */ u8 unk1C1;
} Entity;

s32 func_80050830(s32, s32 *, s32, s32);
u32 func_8008D2AC(s32);

s32 func_8004211C(Entity *arg0, u32 arg1) {
    s32 sp10[3];
    s32 dx;
    s32 dz;
    u32 dist;
    u32 best0;
    u32 best1;
    Entity *found1;
    Entity **ptr;
    Entity *cur;
    Entity *found0;
    u8 *base;

    best0 = 0x7FFFFFFF;
    found0 = NULL;
    best1 = 0x7FFFFFFF;
    found1 = NULL;
    base = D_800CC1A0;
    if (D_800CFBAB != 0) {
        ptr = (Entity **)(base + 0x3C34);
        if (arg1 != 0) {
            best0 = arg1;
        }
        do {
            cur = *ptr;
            if ((cur->flags & 1) && !(cur->unk10E & 0xC000)) {
                dx = arg0->x - cur->x;
                dz = arg0->z - cur->z;
                dist = func_8008D2AC((dx * dx) + (dz * dz));
                sp10[0] = cur->unk84;
                sp10[1] = *(s32 *)(((cur->unk1C1 * 0xAC) + cur->unk198) + 0x60);
                sp10[2] = cur->unk8C;
                if ((cur->unk156 >= 0) && (func_80050830(arg0->unk198 + (arg0->unk1C1 * 0xAC) + 0x5C, sp10, 0x80, 1) == 0)) {
                    if (!(cur->unk10E & 0x2000)) {
                        if (dist < best0) {
                            best0 = dist;
                            found0 = cur;
                        }
                    } else if (dist < best1) {
                        best1 = dist;
                        found1 = cur;
                    }
                }
            }
            do {
                ptr++;
            } while (0);
        } while (ptr != *(Entity ***)(base + 0x214C));
        if (found0 != NULL) {
            arg0->unk1B4 = found0;
            return 1;
        }
        if (found1 != NULL) goto have_found1;
    }
    arg0->unk1B4 = arg0;
    return 0;
have_found1:
    arg0->unk1B4 = found1;
    return 1;
}
