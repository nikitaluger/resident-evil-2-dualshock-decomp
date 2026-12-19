/* identical to func_8001417C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern void *D_800C3A38;
extern s32 D_800CFB2C[];
extern s32 D_800CFBE8;
extern s8 D_800DFBD2;
u32 func_8002C350(s32 arg0);
void func_80031FB0(s32 arg0);
void func_8002C1A0(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8002C2B0(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8005BA00(s32 arg0, s32 *arg1);
void func_80032000(void);

void func_8001417C(void) {
    u32 Fade_stat;

Door_exit_wait:
    Fade_stat = func_8002C350(0);
    if (Fade_stat == 0) {
        func_80031FB0(1);
        goto Door_exit_wait;
    }
    func_8002C1A0(0x200, 0, 7, 1);
    func_8002C2B0(0, 0x7FFF, 0xFFFFFF, 0);
    if (*(u16 *)((u8 *)D_800C3A38 + 0x248) != 0) {
        func_8005BA00(0x10000, &D_800CFBE8);
    }
    D_800DFBD2 = 2;
    D_800CFB2C[0] &= 0xFDFFFFFF;
    func_80032000();
}
