/* identical to func_800200B0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    u8 pad0[2];
    u8 m2;
    u16 m4;
    u16 m6;
    u8 pad8[0x13];
    s8 m1B;
    u8 pad1C[2];
    u8 m1E;
    u8 pad1F[0x15];
    s16 m34;
    s16 m36;
    s16 m38;
} S_800DCBD0;

extern S_800DCBD0 *D_800DCB88;
extern void (*D_8009D824[])();
extern u8 D_800CFD83[];
extern s16 D_800CFDC8;
extern s8 D_800CFDCA;
extern u8 D_800D4B3B[];

s32 func_8004763C(s32 *arg0, s32 arg1, s32 arg2);
void func_80039498(s32 arg0, s32 arg1);
void func_800395D4(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

void func_800200B0(void) {
    s32 sp10[3];
    s32 temp_a0;
    s32 temp_v1;
    u8 *temp_v0;
    S_800DCBD0 *p;

    sp10[0] = D_800DCB88->m34;
    sp10[1] = D_800DCB88->m36;
    sp10[2] = D_800DCB88->m38;
    temp_v0 = (u8 *) func_8004763C(sp10, 0x320, 0x14);
    if (temp_v0 != NULL) {
        if (temp_v0[8] < 0x10) {
            if (D_800DCB88->m1E & 8) {
                D_800CFDC8 = 0x1518;
                D_800CFDCA = 0x1E;
                D_800CFD83[0] |= 0x80;
            }
            func_80039498(8, 0);
            func_800395D4(0xE, 0xB4, 0x3C, 0);
        } else if (D_800DCB88->m1E & 8) {
            D_800D4B3B[0] |= 1;
        }
        D_8009D824[D_800DCB88->m2]();
        return;
    }
    p = D_800DCB88;
    if (p->m1B < 0x14) {
        temp_a0 = p->m4;
        p->m1B = *(volatile u8 *) &p->m1B + 1;
        p->m4 = temp_a0 + ((temp_a0 & 0xFFFF) * 0x26) / 1000;
    } else {
        p->m4 = p->m4;
    }
    {
        u16 ty;
        s32 iy;
        ty = D_800DCB88->m6;
        iy = ty;
        D_800DCB88->m6 = ty + iy / 200;
    }
}
