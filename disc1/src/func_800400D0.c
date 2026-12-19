typedef void (*Fn)(void *, s32, s32);

typedef struct {
    Fn tbl[0x636];
    s32 flags;
} Work;

extern Work gPadTrigger;

void func_8004006C(void *arg0) {
    gPadTrigger.flags |= 0x40;
    *(s32 *)arg0 &= ~4;
    gPadTrigger.tbl[((u8 *)(*(void **)((u8 *)arg0 + 0x1B4)))[8]](arg0, *(s32 *)((u8 *)arg0 + 0x188), *(s32 *)((u8 *)arg0 + 0x18C));
}

void func_800400D0(void *arg0) {
    gPadTrigger.flags |= 0x40;
    *(s32 *)arg0 &= ~4;
    gPadTrigger.tbl[0x40 + ((u8 *)(*(void **)((u8 *)arg0 + 0x1B4)))[8]](arg0, *(s32 *)((u8 *)arg0 + 0x188), *(s32 *)((u8 *)arg0 + 0x18C));
}
