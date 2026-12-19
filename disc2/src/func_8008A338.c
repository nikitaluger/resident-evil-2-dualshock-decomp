/* identical to func_8008A380 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_8008B0C4(s32 arg0);
void *func_80089B8C(void);
s32 func_80089D98(void);
void func_8008BCF8(u8 *arg0, u8 *arg1);
extern s32 D_800AD168[];
extern s32 D_800AD1E8;
extern s32 D_800C3D70[];
extern s32 D_800C3E34;
extern s32 D_800C3E38;

static inline s32 func_helper_8008A380(s32 type, u8 *name, s32 arg2, s32 arg3) {
    void *p;
    s32 id;
    if (D_800C3E38 >= 8) {
        return 0;
    }
    id = ++D_800AD1E8;
    p = func_80089B8C();
    *(s32 *)p = id;
    *(s8 *)((s8 *)p + 4) = type;
    if (name != NULL) {
        func_8008BCF8((s8 *)p + 5, name);
        *(s32 *)((s8 *)p + 0xC) = (s32)name;
    } else {
        *(s32 *)((s8 *)p + 0xC) = 0;
    }
    *(s32 *)((s8 *)p + 0x10) = arg2;
    *(s32 *)((s8 *)p + 0x14) = arg3;
    D_800C3E38 += 1;
    if (func_8008B0C4(0) == 1) {
        if (*(s32 *)((s8 *)&D_800C3D70[D_800C3E34 * 6]) == id) {
            func_80089D98();
        }
    }
    return id;
}

s32 func_8008A338(s32 arg0_in, u8 *arg1, s32 arg2, s32 arg3) {
  s32 arg0;
    s32 result;
  arg0 = arg0_in;
    if (D_800AD168[arg0 & 0xFF] != 0 && arg1 != NULL) {
        result = func_helper_8008A380(2, arg1, 0, 0);
        if (result == 0) {
            return 0;
        }
    }
    return func_helper_8008A380(arg0, arg1, arg2, arg3);
}
