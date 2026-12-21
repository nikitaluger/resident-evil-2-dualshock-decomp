/* identical to func_8004006C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef void (*Fn)(void *, s32, s32);

typedef struct {
    Fn tbl[0x636];
    s32 flags;
} Work;

extern Work padTrigger;

void func_80040088(void *arg0) {
    padTrigger.flags |= 0x40;
    *(s32 *)arg0 &= ~4;
    padTrigger.tbl[((u8 *)(*(void **)((u8 *)arg0 + 0x1B4)))[8]](arg0, *(s32 *)((u8 *)arg0 + 0x188), *(s32 *)((u8 *)arg0 + 0x18C));
}
