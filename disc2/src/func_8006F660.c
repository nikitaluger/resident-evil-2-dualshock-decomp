/* identical to func_8006F6A8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void func_80090358(s32);
s32 func_80012FB8(s32, s32, s32, void *);
s32 func_8002C1A0(s32, s32, s32, s32);
s32 func_8002C350(s32);
s32 func_80031FB0(s32);
s32 func_8005BA00(s32, s32);
void func_8006DE58(void);
void func_8006F17C(void);
void func_80075224(void);
void func_8009061C(s16 *, s32);

typedef struct {
    s8 m00;
    s8 m01;
    char pad02[0x18];
    u8 m1A;
    char pad1B[0xD];
    s8 m28;
    s8 m29;
    char pad2A[0x2E];
    s16 m58;
    s16 m5A;
} D5BF0_t;

extern D5BF0_t D_800D5BA8;
extern u8 D_800AA9FA[];
extern u8 D_800A93D0[];
extern u8 D_800A93D4[];
extern u8 D_800A93D6[];
extern u8 D_800A93D7[];
extern u32 D_80011C88;
extern u16 D_80098DB8;
extern u8 D_80098DBA;
extern s32 D_800D52C0;
extern s32 D_800D52CC;
extern s16 D_800D52D4;
extern u8 D_800D52D6;
extern u8 D_800D69AA;

s32 func_8006F660(void) {
    s16 sp10[4];
    s32 temp_t0;
    s32 temp_v1;
    D5BF0_t *b;
    u8 v;

    b = &D_800D5BA8;
    b->m00 = 1;
    b->m01 = 2;
    b->m29 = 1;
    b->m58 = 0;
    b->m5A = 0;
    b->m28 = 0xA;
    v = D_800D69AA;
    if (v < 5) {
        switch (v) {
        case 0:
            b->m1A = 5;
            break;
        case 1:
            b->m1A = 3;
            break;
        case 2:
            b->m1A = 5;
            break;
        case 3:
            b->m1A = 0x10;
            break;
        case 4:
            b->m1A = 3;
            break;
        }
    }
    temp_v1 = (D_80098DBA << 0x10) + D_80098DB8;
    temp_t0 = *(u16 *)(&D_800AA9FA[b->m1A * 8]) * 8;
    D_800D52D4 = 0xAB;
    D_800D52CC = temp_v1;
    D_800D52C0 = *(s32 *)(&D_800A93D0[temp_t0]);
    D_800D52D6 = *(u8 *)(&D_800A93D7[temp_t0]);
    D_800D52CC = temp_v1 + ((*(u8 *)(&D_800A93D6[temp_t0]) << 0x10) + *(u16 *)(&D_800A93D4[temp_t0]));
    func_80012FB8(0xAB, 0x801A0000, 2, &D_80011C88);
    sp10[0] = 0x1C0;
    sp10[1] = 0x100;
    sp10[2] = 0x40;
    sp10[3] = 0x100;
    func_8009061C(sp10, 0x801A0000);
    func_80090358(0);
    func_8006DE58();
    func_8002C1A0(0x200, -0x1800, 7, 1);
    do {
        func_80031FB0(1);
        func_8006F17C();
        func_80075224();
    } while (func_8002C350(0) == 0);
    return func_8005BA00(0x04090000, 0);
}
