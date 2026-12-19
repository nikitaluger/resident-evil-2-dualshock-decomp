typedef struct {
    u8 f0;
    u8 f1;
    s16 f2;
    s16 f4;
    s16 f6;
} T800A268C;

u8 *func_800397B8(u8 *);
s32 func_800397E4(u8 *);
extern T800A268C *D_800A268C;
extern u8 D_800EAAD8[];

void padVibSet0(s32 arg0, s32 arg1) {
    if (func_800397E4(D_800EAAD8) < 0x20U && arg0 != 0) {
        D_800A268C = (T800A268C *)func_800397B8(D_800EAAD8);
        D_800A268C->f0 = 1;
        D_800A268C->f4 = arg0;
        D_800A268C->f1 = arg0 != 0;
        D_800A268C->f2 = arg1;
        D_800A268C->f6 = 0;
    }
}
