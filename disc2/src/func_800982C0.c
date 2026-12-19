/* identical to func_80098308 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
void func_80097598(void *arg0, s32 arg1);
void func_80096D08(u8 *arg0);

typedef struct {
    u8 pad00[0x14];
    void (*f14)();
    u8 pad18[0x24];
    u8 *f3C;
    u8 pad40[0x06];
    u8 f46;
    u8 pad47[0xA1];
    u8 fE8;
} PadCmd;

s32 func_800982C0(PadCmd *p) {
    if (p->f3C[0] == 0xF3 && p->fE8 == 0) {
        func_80097598(p, 0);
    } else {
        switch (p->f46) {
        case 0:
        case 0xFF:
            break;
        case 1:
            func_80097598(p, 1);
            break;
        case 0xFE:
            func_80097598(p, 0);
            break;
        default:
            if (p->f14 != NULL) {
                p->f14();
            } else {
                func_80096D08((u8 *)p);
            }
            break;
        }
    }
    return 0;
}
