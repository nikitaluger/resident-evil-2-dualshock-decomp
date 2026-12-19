/* identical to func_80021B00 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

void func_80039498(s32, s32);
void func_800395D4(s32, s32, s32, s32);
void *func_8004763C(s32 *, s32, s32);
s32 func_8004FB78(s32 *, s32, s32, s32);
s32 func_8005278C(s16, s16);
void func_8005BA00(s32, s32 *);

extern void (*D_8009D824[])(void);
extern s32 D_800DCB80;
extern void *D_800DCB88;

void func_80021B00(void) {
    s32 sp10[3];
    s32 h;
    s32 var_a0;
    s32 var_v0;
    s32 var_v0_2;
    void *temp_v0_2;

    sp10[0] = (s32) M2C_FIELD(D_800DCB88, s16 *, 0x34);
    sp10[1] = (s32) M2C_FIELD(D_800DCB88, s16 *, 0x36);
    sp10[2] = (s32) M2C_FIELD(D_800DCB88, s16 *, 0x38);
    h = func_8005278C(M2C_FIELD(D_800DCB88, s16 *, 0x34), M2C_FIELD(D_800DCB88, s16 *, 0x38));
    if (h != 0) {
        if (h < M2C_FIELD(D_800DCB88, s16 *, 0x36)) {
            var_v0 = M2C_FIELD(D_800DCB88, u8 *, 2) * 4;
            goto block_11;
        }
        goto block_4;
    }
block_4:
    h = func_8004FB78(sp10, 2, 0x2000, 0);
    temp_v0_2 = func_8004763C(sp10, 0x1F4, 5);
    if (temp_v0_2 != NULL) {
        var_a0 = 0x03060000;
        if (M2C_FIELD(temp_v0_2, s32 *, 0) & 0x2000) {
            var_a0 = 0x03160000;
        }
        func_8005BA00(var_a0 | 1, sp10);
        if ((u8) M2C_FIELD(temp_v0_2, u8 *, 8) < 0x10U) {
            func_80039498(8, 0);
            func_800395D4(0xE, 0xB4, 0x3C, 0);
        }
    } else {
        if (h < sp10[1]) {
            var_v0 = M2C_FIELD(D_800DCB88, u8 *, 2) * 4;
block_11:
            ((void (*)(void)) * ((s32 *)((s8 *)D_8009D824 + var_v0)))();
            return;
        }
        if (D_800DCB80 != 0) {
            if (h != M2C_FIELD(D_800DCB88, s32 *, 0x14)) {
                var_v0_2 = M2C_FIELD(D_800DCB88, u8 *, 2) * 4;
            } else {
                var_v0_2 = M2C_FIELD(D_800DCB88, u8 *, 3) * 4;
            }
            ((void (*)(void)) * ((s32 *)((s8 *)D_8009D824 + var_v0_2)))();
        }
        M2C_FIELD(D_800DCB88, s32 *, 0x14) = h;
    }
}
