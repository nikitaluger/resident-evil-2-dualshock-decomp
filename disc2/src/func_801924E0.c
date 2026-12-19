/* identical to func_801924C8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 D_800CE2B8;
extern u16 D_800CE2BC;
extern s32 D_800CE2C8;
extern s32 D_800CFB2C;
extern u8 D_8019701B;
extern u8 D_80197020;
extern u8 D_80197021;
extern u8 D_80197022;
typedef struct { u8 pad0[2]; u8 m2; u8 m3; u8 pad4[2]; u8 m6; u8 m7; u8 pad8[5]; u8 mD; } TitleStruct;
extern TitleStruct D_80197018;
void func_80039498(s32 arg0, s32 arg1);
void func_80039530(s32 arg0, s32 arg1, s32 arg2);
void func_800395D4(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8005BA00(u32 arg0, void *arg1);
void func_80194258(u8 arg0, u8 arg1, s32 arg2, s32 arg3);
void func_8019640C(void);
void func_801924E0(void) {
    TitleStruct *p;
    s32 var;
    s32 v0val;

    p = &D_80197018;
    if (D_8019701B != 0) {
        if (D_8019701B != 1) {
            return;
        }
        goto main_block;
    }
    D_80197021 = 2;
    D_80197022 = 0;
    D_80197020 = 0;
    D_8019701B = 1;
main_block:
    if (D_800CFB2C < 0) {
        if ((D_800CE2BC & 0x4000) && (p->m7 < 3)) {
            p->m7++;
            func_8005BA00(0x04040000, NULL);
        }
        if ((D_800CE2BC & 0x1000) && (p->m7 != 0)) {
            p->m7--;
            func_8005BA00(0x04040000, NULL);
        }
    }
    func_8019640C();
    func_80194258(p->m7, 0, 0, 0);
    if ((D_800CE2C8 & 0x1000) || (D_800CE2B8 & 0x800)) {
        var = p->m7;
        switch (var) {
        case 0:
            p->m6 = 0;
            p->m2 = 3;
            p->m3 = 0;
            func_80039498(7, 0);
            func_80039530(9, 0xFF, 0);
            func_800395D4(4, 0xFF, 0x3C, 0xA);
            return;
        case 1:
            func_8005BA00(0x04060000, NULL);
            v0val = 1;
            goto shared;
        case 2:
            func_8005BA00(0x04060000, NULL);
            p->m6 = 2;
            v0val = 4;
shared:
            p->m7 = 0;
            p->m2 = (u8)v0val;
            p->m3 = 0;
            p->mD = 0;
            break;
        case 3:
            p->m6 = 3;
            p->m2 = 3;
            p->m3 = 0;
            break;
        }
    }
}
