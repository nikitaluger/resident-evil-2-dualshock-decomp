/* identical to func_8001F2C0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
extern u32 m2c_bits;
extern f32 m2c_fbits;

s32 func_80015FE8();
M2C_UNK func_80020758();
extern void *D_800DCB88;

void func_8001F2C0(void) {
    s16 temp_v0;
    s32 temp_v0_2;
    s32 var_a3;
    s32 var_v0;
    s32 var_v0_2;
    s8 temp_v1;

    if (M2C_FIELD(D_800DCB88, s16 *, 0x4A) != 0) {
        if (((u16) M2C_FIELD(D_800DCB88, u16 *, 0x16) >= 0x10U) && ((u16) M2C_FIELD(D_800DCB88, u16 *, 4) >= 0x1001U)) {
            func_80020758();
        }
        M2C_FIELD(D_800DCB88, u16 *, 0x16) = (u16) (M2C_FIELD(D_800DCB88, u16 *, 0x16) + 1);
    }
    temp_v1 = M2C_FIELD(D_800DCB88, s8 *, 0x1B);
    switch (temp_v1) {
    case 0:
        { void *p; p = D_800DCB88; M2C_FIELD(p, s8 *, 0) = 0; M2C_FIELD(p, s16 *, 0x18) = 0; }
        break;
    case 1:
        if (M2C_FIELD(D_800DCB88, s16 *, 0x42) != 0) {
            M2C_FIELD(D_800DCB88, s16 *, 0x42) = (s16) (M2C_FIELD(D_800DCB88, s16 *, 0x42) - 1);
            M2C_FIELD(D_800DCB88, u16 *, 4) = (u16) ((M2C_FIELD(D_800DCB88, u16 *, 4) * 0x3DE) / 1000);
            M2C_FIELD(D_800DCB88, u16 *, 6) = (u16) ((M2C_FIELD(D_800DCB88, u16 *, 6) * 0x3D4) / 1000);
        } else {
            M2C_FIELD(D_800DCB88, s8 *, 0x1B) = 0;
        }
        break;
    case 2:
        if (M2C_FIELD(D_800DCB88, s16 *, 0x42) != 0) {
            M2C_FIELD(D_800DCB88, s16 *, 0x42) = (s16) (M2C_FIELD(D_800DCB88, s16 *, 0x42) - 1);
            M2C_FIELD(D_800DCB88, u16 *, 4) = (u16) ((M2C_FIELD(D_800DCB88, u16 *, 4) * 0x3F1) / 1000);
            M2C_FIELD(D_800DCB88, u16 *, 6) = (u16) ((M2C_FIELD(D_800DCB88, u16 *, 6) * 0x3EA) / 1000);
        } else {
            M2C_FIELD(D_800DCB88, s8 *, 0x1B) = 1;
            M2C_FIELD(D_800DCB88, s16 *, 0x42) = (s16) ((func_80015FE8() % 11) + 0x5A);
        }
        break;
    case 3:
        temp_v0 = M2C_FIELD(D_800DCB88, s16 *, 0x42);
        if (temp_v0 != 0) {
            M2C_FIELD(D_800DCB88, s16 *, 0x42) = (s16) (temp_v0 - 1);
        } else {
            M2C_FIELD(D_800DCB88, s8 *, 0x1B) = 2;
            M2C_FIELD(D_800DCB88, s16 *, 0x42) = (s16) ((func_80015FE8() % 8) + 0x1E);
        }
        break;
    }
}
