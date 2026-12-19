/* identical to func_8006EFD8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void func_80090358(s32);
s32 func_80012FB8(s32, s32, s32, void *);
s32 func_8002C1A0(s32, s32, s32, s32);
s32 func_8002C350(s32);
s32 func_80031FB0(s32);
s32 func_8005BA00(s32, s32);
void func_8006DE58(void);
void func_8006E0D8(void);
s8 func_8006E7A8(s16, s16);
void func_80075224(void);
void func_8009061C(s16 *, s32);
extern u8 D_800AA9FA[];
extern u8 D_800A93D0[];
extern u8 D_800A93D4[];
extern u8 D_800A93D6[];
extern u8 D_800A93D7[];
extern u32 D_80011C88;
extern u16 D_80098DB8;
extern u8 D_80098DBA;
extern s16 D_800D47D4;
extern s16 D_800D47D6;
extern s32 D_800D52C0;
extern s32 D_800D52CC;
extern s16 D_800D52D4;
extern u8 D_800D52D6;
extern s8 D_800D5BA8;
extern s8 D_800D5BA9;
extern s8 D_800D5BC2;
extern s16 D_800D5C00;
extern s16 D_800D5C02;

void func_8006EF90(void) {
    struct { s16 x; s16 y; s16 w; s16 h; } rect;
    s32 temp_t0;
    s32 temp_v1;
    s8 temp_v0;

    D_800D5BA8 = 1;
    D_800D5BA9 = 2;
    temp_v0 = func_8006E7A8(D_800D47D4, D_800D47D6);
    D_800D5BC2 = temp_v0;
    temp_v1 = (D_80098DBA << 0x10) + D_80098DB8;
    temp_t0 = *(u16 *)(&D_800AA9FA[(temp_v0 & 0xFF) * 8]) * 8;
    D_800D52D4 = 0xAB;
    D_800D52CC = temp_v1;
    D_800D52C0 = *(s32 *)(&D_800A93D0[temp_t0]);
    D_800D52D6 = *(u8 *)(&D_800A93D7[temp_t0]);
    D_800D52CC = temp_v1 + ((*(u8 *)(&D_800A93D6[temp_t0]) << 0x10) + *(u16 *)(&D_800A93D4[temp_t0]));
    func_80012FB8(0xAB, 0x801A0000, 2, &D_80011C88);
    rect.x = 0x1C0;
    rect.y = 0x100;
    rect.w = 0x40;
    rect.h = 0x100;
    func_8009061C((s16 *) &rect, 0x801A0000);
    func_80090358(0);
    D_800D5C00 = 0;
    D_800D5C02 = 0;
    func_8006DE58();
    func_8002C1A0(0x200, -0x1800, 7, 1);
    do {
        func_80031FB0(1);
        func_8006E0D8();
        func_80075224();
    } while (func_8002C350(0) == 0);
    func_8005BA00(0x04090000, 0);
}
