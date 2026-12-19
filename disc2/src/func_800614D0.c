/* identical to func_800614F8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    u16 v[3];
} Rec6;

extern Rec6 D_8001195C;

void func_8002959C(void *arg0, s32 arg1, s32 arg2, s32 arg3);

void func_800614D0(u8 *arg0) {
    Rec6 sp10;

    sp10 = D_8001195C;
    switch (arg0[6]) {
    case 0:
        *(s32 *)(arg0 + 0x14C) = sp10.v[*(s8 *)(arg0 + 0x151)] + 0x70000;
        arg0[6] = 1;
    case 1:
        func_8002959C(arg0, *(s32 *)(arg0 + 0x180), *(s32 *)(arg0 + 0x184), 0x200);
        break;
    }
}
