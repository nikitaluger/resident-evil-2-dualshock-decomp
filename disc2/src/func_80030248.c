/* identical to func_8003022C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void func_80030298(s32 *arg0);
void func_800316C4(s32 *arg0);
void func_80031AE0(void);
extern s32 D_800E2A68;
extern u8 D_800E86F4;

void func_80030248(void) {
    s32 *p;

    p = &D_800E2A68;
    if (D_800E86F4 & 0x80) {
        func_80030298(p);
    }
    func_800316C4(p);
    func_80031AE0();
}
