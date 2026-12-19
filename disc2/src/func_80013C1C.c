/* identical to func_80013C1C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
extern void *D_800C3A38;
extern s32 D_800C3A3C;
extern void *D_800CE508;
extern s32 D_800CFB2C[];
extern s16 D_800CFBA8;
extern s16 D_800D47BC;
extern s16 D_800D47BE;
extern s16 D_800D47C0;
extern s16 D_800D47C2;
extern s32 D_800D4DB4;
typedef struct { u8 pad0[0x5D4]; s32 *pScd; } BigF;
extern BigF D_800D86A0;
typedef struct { s32 m0; s32 m4; s32 m8; s32 mC; s32 m10; s32 m14; s32 m18; s32 m1C; } Rec1082C;
extern Rec1082C D_8001082C;
typedef struct { u32 m0; u8 pad4[0x20]; s32 m24; } RecD4DD8;
extern RecD4DD8 D_800D4D90;
typedef struct { s32 m0; s32 m4; u8 pad8[4]; s32 mC; s32 m10; s32 m14; u8 pad18[0x216]; s16 m22E; u8 pad230[0x18]; s16 m248; } RecC3A80;
void func_80015064(void);
s32 func_800769F8(s32 arg0);
s32 func_80076B18(s32 arg0, s32 *arg1, s32 arg2, s32 arg3);
void func_800530C4(u8 *pSce, u32 Evt_no);
void func_8008DDDC(s32 arg0);
void func_80076C68(void *arg0, void *arg1);
void func_8002BDA8(s32 arg0, s32 arg1);
void func_80013C1C(void) {
    Rec1082C buf;
    s32 var_a0;
    s32 var_a1;
    s32 var_a2;
    s32 var_a3;
    u16 *var_v1;
    void *pX;
    void *pY;
    buf = D_8001082C;
    D_800C3A3C = 1;
    func_80015064();
    D_800C3A38 = (void *)0x801BD000;
    var_a2 = 9;
    var_a3 = (s32)&D_800D4DB4;
    var_a1 = 0x801BDDF8;
    D_800CFB2C[0] |= 0x02000000;
    do {
        *(s32 *)var_a3 = var_a1;
        var_a3 -= 4;
        var_a2 -= 1;
        var_a1 -= 0x14C;
    } while (var_a2 >= 0);
    var_v1 = (u16 *)D_800D4D90.m0;
    if ((u32)(D_800D4DB4 + 0x146) >= (u32)var_v1) {
        do {
            *var_v1 = 0;
            var_v1 += 1;
        } while ((u32)(D_800D4D90.m24 + 0x146) >= (u32)var_v1);
    }
    D_800CFBA8 = 0x1F15;
    var_a0 = *(s32 *)0x801A1004;
    var_a0 += 0x801A1000;
    *(s32 *)0x801A1004 = var_a0;
    *(s32 *)0x801A1000 += 0x801A1000;
    ((RecC3A80 *)D_800C3A38)->m0 = var_a0;
    func_800769F8(var_a0);
    pX = D_800C3A38;
    var_a1 = *(s32 *)0x801A1000;
    ((RecC3A80 *)pX)->m4 = var_a1;
    pX = D_800CE508;
    if (((u8 *)pX)[0xC] != 0x28) {
        var_a0 = 1;
        var_a2 = 0x15;
        var_a3 = 0x1F;
    } else {
        var_a0 = 1;
        var_a2 = 0;
        var_a3 = 0;
    }
    func_80076B18(var_a0, (s32 *)var_a1, var_a2, var_a3);
    var_a2 = 0xA;
    var_a3 = -1;
    var_a1 = (s32)&D_800D86A0;
    D_800C3A3C = 0;
    ((RecC3A80 *)D_800C3A38)->mC = 3;
    ((RecC3A80 *)D_800C3A38)->m10 = 0x140;
    ((RecC3A80 *)D_800C3A38)->m14 = 0xF0;
    ((RecC3A80 *)D_800C3A38)->m22E = 0;
    ((RecC3A80 *)D_800C3A38)->m4 = ((RecC3A80 *)D_800C3A38)->m4 + 0xC;
    do {
        ((u8 *)var_a1)[3] = (u8)var_a2;
        ((u8 *)var_a1)[1] = 0;
        ((u8 *)var_a1)[2] = 0;
        ((u8 *)var_a1)[4] = (u8)var_a3;
        ((u8 *)var_a1)[8] = (u8)var_a3;
        var_a1 += 0x174;
    } while (++var_a2 < 0xE);
    D_800D86A0.pScd = (s32 *)0x801A1008;
    func_800530C4((u8 *)&D_800D86A0, 0);
    func_8008DDDC(0x122);
    func_80076C68(&buf.m4, &buf.m10);
    func_8002BDA8(2, 0);
    var_a0 = (s32)D_800CE508;
    D_800D47BC = ((u8 *)var_a0)[0xD] & 0xFF7F;
    D_800D47BE = 1;
    var_v1 = (u16 *)D_800C3A38;
    D_800D47C0 = ((u8 *)var_a0)[0xD] & 0x80;
    D_800D47C2 = ((u8 *)var_a0)[0xC];
    *(s16 *)((u8 *)var_v1 + 0x248) = 0;
}
