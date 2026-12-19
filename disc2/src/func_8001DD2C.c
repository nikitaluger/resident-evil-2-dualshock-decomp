/* identical to func_8001DD2C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_80015FE8();
typedef struct {
    char pad0[2];
    u8 f02;
    char pad03[8];
    u8 f0B;
    char pad0C[6];
    u16 f12;
    u16 f14;
    u16 f16;
    u16 f18;
    char pad1A[5];
    u8 f1F;
    u8 f20;
    u8 f21;
    char pad22[8];
    u16 f2A;
    char pad2C[0x44];
    u8 *f70;
    s32 pad74;
    u8 *f78;
} Obj;

typedef struct { char b[24]; } Copy24;

extern Obj *D_800DCB88;

void func_8001DD2C(void) {
    u8 *entry;

    D_800DCB88->f18 = D_800DCB88->f12;
    D_800DCB88->f2A |= D_800DCB88->f14;
    D_800DCB88->f21 = D_800DCB88->f02 + (func_80015FE8() % (D_800DCB88->f16 + 1));
    entry = D_800DCB88->f70 + D_800DCB88->f21 * 8;
    D_800DCB88->f20 = entry[2];
    D_800DCB88->f1F += D_800DCB88->f0B;
    *(Copy24 *)D_800DCB88 = *(Copy24 *)(D_800DCB88->f78 + D_800DCB88->f1F * 24);
}
