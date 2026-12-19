/* identical to func_8009273C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    void (*fn)(s32 arg0, s32 arg1);
    s32 a1;
    s32 a2;
    u8 pad[0x54];
} CdlCmd;

void func_8008609C(s32 arg0, s32 arg1);
s32 func_800861B8(s32 arg0);

extern volatile s32 *D_800B2790;
extern volatile s32 *D_800B279C;
extern s32 D_800B26C4[];
extern void (*D_800B26C8)(void);
extern volatile s32 D_800B27B0;
extern volatile s32 D_800B27B4;
extern volatile s32 D_800B27B8;
extern volatile s32 D_800B27C0;
extern volatile s32 D_800B27C4;
extern s32 D_800B27CC;
extern volatile CdlCmd D_800E8950[];

s32 func_800926F4(void) {
    volatile s32 *p;

    if (*D_800B279C & 0x01000000) {
        return 1;
    }
    D_800B27CC = func_800861B8(0);
    if ((D_800B27C0 != D_800B27C4) && !(*D_800B279C & 0x01000000)) {
        p = &D_800B27B0;
        do {
            if ((((D_800B27C4 + 1) & 0x3F) == D_800B27C0) && (D_800B26C8 == NULL)) {
                func_8008609C(2, 0);
            }
            while (!(*D_800B2790 & 0x04000000)) {
            }
            D_800E8950[D_800B27C4].fn(D_800E8950[D_800B27C4].a1, D_800E8950[D_800B27C4].a2);
            *p = (s32)D_800E8950[D_800B27C4].fn;
            D_800B27B4 = D_800E8950[D_800B27C4].a1;
            D_800B27B8 = D_800E8950[D_800B27C4].a2;
            D_800B27C4 = (D_800B27C4 + 1) & 0x3F;
        } while ((D_800B27C0 != D_800B27C4) && !(*D_800B279C & 0x01000000));
    }
    func_800861B8(D_800B27CC);
    if ((D_800B27C0 == D_800B27C4) && !(*D_800B279C & 0x01000000) && (D_800B26C4[0] != 0) && (D_800B26C8 != NULL)) {
        volatile s32 *q;

        q = &D_800B26C4[0];
        *q = 0;
        D_800B26C8();
    }
    return (D_800B27C0 - D_800B27C4) & 0x3F;
}
