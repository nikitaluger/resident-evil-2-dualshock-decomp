/* identical to func_80068CD4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
#ifndef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr *)((s8 *)(expr) + (offset)))
#endif

extern u8 D_800D5BB0;
extern u8 D_800D5BB2;
extern char D_800D5BA8[];
extern s16 D_800D47A8;
extern char D_800CFBB0[];
extern u16 D_800CFCBE[];
extern s32 D_800CFB90;
extern char D_800D49F4[];
extern char D_800D49F5[];
extern u16 D_800CFD04[];
extern s8 D_800DFBD2;
extern s8 D_800DFBD3;
extern s16 D_800D47D8[];
extern u8 D_800D4DB8;
extern u8 D_800CFBAA;
extern void *D_800CE2DC;
extern s32 D_800DCB84;

void func_80032000(void);
void func_80041038(void *arg0);
void func_80069EEC(s32 arg0);
s32 func_8002BDA8(s32 arg0, s32 arg1);
s32 func_8002E564(void *arg0);
s32 func_80032128(s32 arg0, void *arg1);
s32 func_800408E4(void *arg0);
void func_80059C4C(u16 arg0);
s32 func_80069210(void *arg0);
void func_8008DDBC(s32 arg0, s32 arg1);
void func_8008DDDC(s32 arg0);

void func_80068CD4(void) {
    s32 once_0;
    char *pSt;
    char *pPl;
    u8 old8;
    u8 oldA;
    u16 temp_a0;
    u16 *pWep;
    s16 *p4820;
    s8 var_v0;

    func_80069EEC(1);
    do { pSt = D_800D5BA8; } while (0);
    if ((D_800D47A8 == 0x32) || (D_800D47A8 == 0x4B) || (D_800D47A8 == 0x43)) {
        do { old8 = *(u8 *)(pSt + 8); } while (0);
        oldA = *(u8 *)(pSt + 0xA);
        *(u8 *)(pSt + 0xE03) = 1;
        D_800D5BB0 = 0x80;
        D_800D5BB2 = 0;
        *(u8 *)(pSt + 0xE04) = old8;
        *(u8 *)(pSt + 0xE05) = oldA;
    }
    if (*(u8 *)(pSt + 0x10) == 1) {
        pPl = D_800CFBB0;
        func_80069210(pPl);
        func_80041038(pPl);
        func_800408E4(pPl);
    }
    if (*(u8 *)(pSt + 0xB) != *(u8 *)(pSt + 0xA)) {
        pWep = &D_800CFCBE[0];
        temp_a0 = *pWep & 0xF000;
        *pWep = temp_a0;
        if (*(u8 *)(pSt + 0xA) != 0) {
            *pWep = temp_a0 | *(u8 *)(D_800D49F4 + (*(u8 *)(pSt + 8) * 4));
        }
join_0:
        pPl = D_800CFBB0;
        func_80041038(pPl);
        func_800408E4(pPl);
        if (D_800CFB90 & 0x10000) {
            func_8002E564(pPl);
        }
        func_80059C4C(D_800CFCBE[0]);
    do { once_0 = 0; } while (0); if (once_0) goto join_0;
    }
    if (*(u8 *)(pSt + 0x10) == 2) { D_800DFBD3 = (s8) (1); } else { D_800DFBD3 = (s8) (2); }
    *(u8 *)(pSt + 0x10) = 0;
    if (*(u8 *)(D_800D49F5 + (*(u8 *)(pSt + 8) * 4)) != 0) {
        D_800CFD04[0] |= 1;
    }
    D_800DFBD2 = 2;
    func_8002BDA8(0, 0);
    func_8008DDBC(0xA0, 0x78);
    p4820 = &D_800D47D8[0];
    func_8008DDDC(M2C_FIELD((s8 *)(*p4820 << 5) + M2C_FIELD(D_800CE2DC, s32, 0x24), u16, 2) >> 7);
    *p4820 = (s16)D_800D4DB8;
    D_800CFBAA = D_800D4DB8;
    M2C_FIELD(D_800CE2DC, s32, 0x2C) = D_800DCB84;
    func_80032128(0, D_800CE2DC);
    func_80032000();
}
