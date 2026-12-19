/* identical to func_8003947C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    u8 f0;
    u8 f1;
    s16 f2;
    s16 f4;
    s16 f6;
} T800A268C;

u8 *func_800397D4(u8 *);
s32 func_80039800(u8 *);
extern T800A268C *D_800A2648;
extern u8 D_800EAA90[];

void func_80039498(s32 arg0, s32 arg1) {
    if (func_80039800(D_800EAA90) < 0x20U && arg0 != 0) {
        D_800A2648 = (T800A268C *)func_800397D4(D_800EAA90);
        D_800A2648->f0 = 1;
        D_800A2648->f4 = arg0;
        D_800A2648->f1 = arg0 != 0;
        D_800A2648->f2 = arg1;
        D_800A2648->f6 = 0;
    }
}
