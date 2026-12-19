s32 resolveActorBoxCollision(void *, void *);
void func_80035408(void *, void *);

extern void **D_800CE334;
extern void *D_800CFE14[];

void func_800355C4(void *arg0) {
    void **p;
    void *e;
    s16 flags;
    u32 bit;

    func_80035408(arg0, (u8 *)arg0 + 0x38);
    *(u8 *)((u8 *)arg0 + 0xD) = 0xFF;
    bit = 0x8000;
    flags = 0;
    for (p = D_800CFE14; p != D_800CE334; p++) {
        e = *p;
        if (arg0 != e && (*(u32 *)e & 1) && resolveActorBoxCollision(e, arg0) != 0) {
            flags |= bit;
        }
        bit >>= 1;
    }
    *(s16 *)((u8 *)arg0 + 0xE) = flags;
}
