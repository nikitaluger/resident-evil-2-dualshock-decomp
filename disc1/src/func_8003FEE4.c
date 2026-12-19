/* identical to func_8003F600 (matched), with its names changed by decompdecomp */
typedef void (*Fn3)(void *, s32, s32);

typedef struct {
    Fn3 tbl[0x636];
    s32 flags;
} Work;

extern Work gPadTrigger;
extern Fn3 D_800A40FC[];

void func_8003FEE4(void *arg0) {
    gPadTrigger.flags |= 0x40;
    D_800A40FC[((u8 *)arg0)[5]](arg0, *(s32 *)((u8 *)arg0 + 0x108), *(s32 *)((u8 *)arg0 + 0x17C));
}
