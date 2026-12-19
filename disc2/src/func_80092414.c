/* identical to func_8009245C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    void (*fn)(s32 *arg0, s32 arg1);
    s32 *a1;
    s32 a2;
    s32 data[21];
} CdlCmd8009245C;

void func_8008609C(s32 arg0, s32 arg1);
s32 func_800861B8(s32 arg0);
s32 func_800926F4(void);
void func_80092C84(void);
s32 func_80092CB8(void);

extern u8 D_800B26BD;
extern s32 D_800B26C4;
extern s32 D_800B26C8;
extern volatile s32 *D_800B2790;
extern volatile s32 *D_800B279C;
extern volatile s32 D_800B27B0[];
typedef struct { s32 value; } __repair_global_s32;
extern __repair_global_s32 D_800B27C8;
extern volatile s32 D_800B27C0;
extern volatile s32 D_800B27C4;
extern volatile CdlCmd8009245C D_800E8950[];

s32 func_80092414(void (*arg0)(s32 *arg1, s32 arg3), s32 *arg1, s32 arg2, s32 arg3) {
    s32 *p;
    s32 i;

    func_80092C84();
    while (((D_800B27C0 + 1) & 0x3F) == D_800B27C4) {
        if (func_80092CB8() != 0) {
            return -1;
        }
        func_800926F4();
    }
    D_800B27C8.value = func_800861B8(0);
    D_800B26C4 = 1;
    if ((D_800B26BD == 0) || ((D_800B27C0 == D_800B27C4) && !(*D_800B279C & 0x01000000) && (D_800B26C8 == 0))) {
        while (!(*D_800B2790 & 0x04000000)) {
        }
        arg0(arg1, arg3);
        D_800B27B0[0] = (s32)arg0;
        D_800B27B0[1] = (s32)arg1;
        D_800B27B0[2] = arg3;
        func_800861B8(D_800B27C8.value);
        return 0;
    }
    func_8008609C(2, (s32)func_800926F4);
    if (arg2 != 0) {
        for (i = 0; i < arg2 / 4; i++) {
            D_800E8950[D_800B27C0].data[i] = arg1[i];
        }
        D_800E8950[D_800B27C0].a1 = D_800E8950[D_800B27C0].data;
    } else {
        D_800E8950[D_800B27C0].a1 = arg1;
    }
    D_800E8950[D_800B27C0].a2 = arg3;
    D_800E8950[D_800B27C0].fn = arg0;
    D_800B27C0 = (D_800B27C0 + 1) & 0x3F;
    func_800861B8(D_800B27C8.value);
    func_800926F4();
    return (D_800B27C0 - D_800B27C4) & 0x3F;
}
