/* identical to func_800355C4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_80034D28(void *, void *);
void func_80035424(void *, void *);

extern void **D_800CE2EC;
extern void *D_800CFDCC[];

void func_800355E0(void *arg0) {
    void **p;
    void *e;
    s16 flags;
    u32 bit;

    func_80035424(arg0, (u8 *)arg0 + 0x38);
    *(u8 *)((u8 *)arg0 + 0xD) = 0xFF;
    bit = 0x8000;
    flags = 0;
    for (p = D_800CFDCC; p != D_800CE2EC; p++) {
        e = *p;
        if (arg0 != e && (*(u32 *)e & 1) && func_80034D28(e, arg0) != 0) {
            flags |= bit;
        }
        bit >>= 1;
    }
    *(s16 *)((u8 *)arg0 + 0xE) = flags;
}
