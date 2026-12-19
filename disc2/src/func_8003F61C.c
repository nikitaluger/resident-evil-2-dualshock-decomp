/* identical to func_8003FEE4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* identical to func_8003F600 (matched), with its names changed by decompdecomp */
typedef void (*Fn3)(void *, s32, s32);

typedef struct {
    Fn3 tbl[0x636];
    s32 flags;
} Work;

extern Work D_800CE2B8;
extern Fn3 D_800A40A0[];

void func_8003F61C(void *arg0) {
    D_800CE2B8.flags |= 0x40;
    D_800A40A0[((u8 *)arg0)[5]](arg0, *(s32 *)((u8 *)arg0 + 0x108), *(s32 *)((u8 *)arg0 + 0x17C));
}
