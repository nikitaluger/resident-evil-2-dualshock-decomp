void func_80052B38(void);
void func_80052CA0(void);
void func_80052E20(void);
void initRoomRuntime(void);
void func_80053138(s32 arg0, s32 arg1);
void func_80053244(void);
void func_800532D8(void);
void func_80053394(void);
s32 func_800534C4(s32 arg0, s32 arg1);
void func_800536C4(void);
void setFlagBit(s32 arg0, u32 arg1);
void FlgOff(s32 arg0, u32 arg1);
s32 Check_event_flg(s32 arg0, u32 arg1);
void func_80010778(s32 arg0, s32 *arg1, s32 arg2);
extern u8 D_800A74C8[];
extern void *pRoom;
extern s32 gSystemFlg[];
extern s16 D_800D481C;
extern s16 D_800D481E;
extern s32 D_800D8CBC;
extern s8 D_800D8CC8;

void Sce_scheduler_set(void) {
    if (gSystemFlg[0] & 0x01000000) {
        if (Check_event_flg((s32)&gSystemFlg[0x1366], func_800534C4(D_800D481C, D_800D481E)) == 0) {
            setFlagBit((s32)&gSystemFlg[0x1338], 0xFF);
        } else {
            FlgOff((s32)&gSystemFlg[0x1338], 0xFF);
        }
    }
    func_80010778(0x1F800000, (s32 *)D_800A74C8, 0x400);
    func_80052CA0();
    func_80052E20();
    initRoomRuntime();
    D_800D8CC8 = 0;
    D_800D8CBC = *(s32 *)((u8 *)pRoom + 0x48);
    func_80053138(0, 0);
    D_800D8CBC = *(s32 *)((u8 *)pRoom + 0x4C);
    func_80053138(1, 0);
    func_800536C4();
    func_80052B38();
    func_80053244();
    func_800532D8();
    func_80053394();
}
