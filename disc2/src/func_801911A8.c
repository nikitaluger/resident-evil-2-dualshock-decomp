/* identical to func_801911A8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern void *D_800CE2DC;
extern s16 D_800D47D8;

void func_8002C1A0(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_80191328(void);
void func_8019162C(void);

typedef struct {
    char pad0[0x2C];
    s32 m2C;
} S_D_800CE324;

typedef struct {
    char pad0[0x1B6];
    u16 m1B6;
    u16 m1B8;
} S_func_801936BC;
extern S_func_801936BC D_801936BC;

typedef struct {
    char pad0[0x4];
    u8 m4;
    u8 m5;
    u8 m6;
    char pad7[0x1B];
    u16 m22;
} S_temp;

void func_801911A8(void) {
    S_temp *temp_s0;
    u16 temp_v0;
    u8 t;
    u8 dec;
    u16 m22;

    temp_s0 = (S_temp *)(((S_D_800CE324 *)D_800CE2DC)->m2C + D_800D47D8 * 0x28);
    func_8019162C();
    func_80191328();

    temp_v0 = D_801936BC.m1B8 + 1;
    D_801936BC.m1B8 = temp_v0;
    if ((s16)temp_v0 == 0x6E) {
        func_8002C1A0(0x200, 0x200, 7, 3);
    }
    if ((s16)D_801936BC.m1B8 >= 0xA3) {
        D_801936BC.m1B6++;
    }

    t = temp_s0->m4;
    dec = t - 1;
    if (t == 0) {
        dec = 0;
    }
    t = temp_s0->m5;
    temp_s0->m4 = dec;
    if (t != 0) {
        dec = t - 1;
    } else {
        dec = 0;
    }
    t = temp_s0->m6;
    temp_s0->m5 = dec;
    if (t != 0) {
        t = t - 1;
    } else {
        t = 0;
    }
    m22 = temp_s0->m22;
    temp_s0->m6 = t;
    if (m22 >= 0x65U) {
        temp_v0 = m22 - 0x64;
    } else {
        temp_v0 = m22;
    }
    temp_s0->m22 = temp_v0;
}
