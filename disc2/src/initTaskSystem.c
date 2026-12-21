/* identical to func_80031CC0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 gTaskList[];
extern u8 gTaskWorkPtr[];
extern u8 gTaskGp[];
extern u8 gTaskStack0[];
extern u8 gTaskStack1[];
extern u8 gTaskStack2[];
s32 getGp();

/* Task system initializer: clears 3 task slots, assigns each a memory work block with flag 0x404, a gp value, and a stack pointer. */ void initTaskSystem(void) {
    s32 slot;
    s32 slotOff;
    s32 workOff;
    s32 flag;
    u8 *gpValue;
    u8 *workPtr;

    gpValue = (u8 *)0x100;
    slot = 0;
    flag = 0x404;
    workOff = 0xC0;
    slotOff = 0;
    for (; slot < 3; slot++) {
        *(u16 *)(gTaskList + slotOff) = 0;
        workPtr = (u8 *)(*(u32 *)(gpValue + 0x10) + workOff);
        workOff += 0xC0;
        *(u8 **)(gTaskWorkPtr + slotOff) = workPtr;
        *(u32 *)(workPtr + 0x94) = flag;
        *(u8 **)(gTaskGp + slotOff) = (u8 *)getGp();
        slotOff += 0x80;
    }
    *(u32 *)gTaskStack0 = 0x801FFB00;
    *(u32 *)gTaskStack1 = 0x801FF400;
    *(u32 *)gTaskStack2 = 0x801FED00;
}
