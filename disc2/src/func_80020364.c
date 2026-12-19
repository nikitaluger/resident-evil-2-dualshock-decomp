/* identical to func_80020364 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_80015FE8(void);
typedef struct {
    char pad0[0xC];
    s16 mC;
    s16 mE;
    s16 m10;
    u16 m12;
    char pad14[0x2E];
    union { s8 b42; s16 w42; };
    char pad44[0x6];
    s16 m4A;
} Obj;

extern Obj *D_800DCB88;

void func_80020364(void) {
    s16 temp_v0;
    s8 temp_a0;

    if (D_800DCB88->m12 != 0) {
        if (D_800DCB88->mE < D_800DCB88->m4A) {
            D_800DCB88->mC = (s16)(D_800DCB88->b42 * ((func_80015FE8() % 70) + 0x32));
            D_800DCB88->m10 = (s16)((temp_a0 = D_800DCB88->b42) * (func_80015FE8() % 50));
            temp_v0 = (s16)((func_80015FE8() % 20) + 0x28);
            D_800DCB88->m12 = 0;
            D_800DCB88->mE = temp_v0;
            D_800DCB88->w42 = (s8)(D_800DCB88->b42 * -1);
            D_800DCB88->m4A = (s16)(-(temp_v0 * 3) / 10);
        }
    } else if (D_800DCB88->mE <= 0) {
        D_800DCB88->m12 = 1;
    }
}
