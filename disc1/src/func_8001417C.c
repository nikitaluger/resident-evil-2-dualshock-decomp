extern void *pDoor;
extern s32 gSystemFlg[];
extern s32 Player_Pos_x;
extern s8 gMainVloop;
u32 func_8002C350(s32 arg0);
void TaskSleep(s32 arg0);
void func_8002C1A0(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8002C2B0(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void stageSoundEffect(s32 arg0, s32 *arg1);
void func_80031FE4(void);

void func_8001417C(void) {
    u32 Fade_stat;

Door_exit_wait:
    Fade_stat = func_8002C350(0);
    if (Fade_stat == 0) {
        TaskSleep(1);
        goto Door_exit_wait;
    }
    func_8002C1A0(0x200, 0, 7, 1);
    func_8002C2B0(0, 0x7FFF, 0xFFFFFF, 0);
    if (*(u16 *)((u8 *)pDoor + 0x248) != 0) {
        stageSoundEffect(0x10000, &Player_Pos_x);
    }
    gMainVloop = 2;
    gSystemFlg[0] &= 0xFDFFFFFF;
    func_80031FE4();
}
