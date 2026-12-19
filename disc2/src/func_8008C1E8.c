/* identical to func_8008C230 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_80085E58(s32 arg0);
typedef struct {
    u8 b[4];
} U4;

extern s32 D_800AD2C0;
extern s32 D_800AD2C4;
extern s32 D_800AD2C8;
extern s32 D_800AD2CC;
extern s32 D_800AD2D4;
extern s32 D_800AD2D8;
extern s32 D_800AD2E0;

extern void (*func_8008C2F8)(void);
extern void (*func_8008C4EC)(void);

void *func_8008C090(s32 arg0);
s32 func_8008A560(s32 arg0, U4 *arg1, s32 arg2, void *arg3, s32 arg4);
s32 func_80085E58(s32 arg0);
s32 func_8008CC58(void *arg0);

s32 func_8008C1E8(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    U4 sp18;
    s32 temp_s0;

    if (D_800AD2E0 == 1) {
        return 0;
    }
    D_800AD2C0 = 0x200;
    D_800AD2C4 = arg2;
    D_800AD2C8 = arg1;
    if (arg0 == NULL) {
        sp18 = *(U4 *)func_8008C090(0);
        arg3 |= 0x20;
    } else {
        sp18 = *(U4 *)arg0;
        arg3 |= 0x20;
    }
    temp_s0 = func_8008A560(arg3 & 0xFF, &sp18, 6, &func_8008C2F8, -1);
    D_800AD2D8 = func_80085E58(-1);
    if (D_800AD2CC & 1) {
        D_800AD2D4 = func_8008CC58(&func_8008C4EC);
    }
    D_800AD2E0 = 1;
    return temp_s0;
}
