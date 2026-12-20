s32 MessPrint();
s32 TaskSleep();
s16 func_801BFD9C();
s32 checkMemoryCard();
extern char D_801C3E1C[];
extern u16 D_801C426E;
extern u16 D_801C42F6;

s32 func_801C2DE8(void) {
    s32 temp_s0;
    s32 temp_s1;

    MessPrint(func_801BFD9C(0x4B, 1), 0xB2, D_801C426E + D_801C3E1C, 0x4002);
    MessPrint(func_801BFD9C(0x4B, 1), 0xC0, D_801C42F6 + D_801C3E1C, 0x4002);
    TaskSleep(2);
    temp_s0 = checkMemoryCard(0) & 1;
    temp_s1 = checkMemoryCard(1) & 1;
    temp_s0 |= temp_s1 * 2;
    return temp_s0;
}
