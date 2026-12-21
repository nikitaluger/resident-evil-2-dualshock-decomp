typedef struct { s16 v[6]; } S16_6;

extern S16_6 D_80011030;
extern u16 gPlayerStatus;
extern s8 D_800D8CF8[];
extern s16 D_800D8CFC[];
extern s16 D_800D8CFE[];
extern s16 D_800D8D00[];

void espResetWeaponPartState(void *);
s32 espCall(s32, s16, s32, s16 *);
void padVibSet0(s32, s32);
void padVibSet1(s32, s32, s32);
void stageSoundEffect(s32, void *);
s32 checkEquippedItemUsable(s32);

/**
 * Per-frame update of an ESP effect object: in state 1 it spawns a fan of five particles using the
 * offset table and a variant bit, in state 8 it resets the effect once its timer has elapsed, and in
 * the end state it runs the cleanup and triggers the effect sound. Each particle slot returned by
 * espCall is filled with a lifetime, a table-driven velocity pair and a position.
 */
void espFanBurstUpdate(void *pWork) {
    s16 spawnVec[3];
    S16_6 offsetTbl;
    s32 posBase;
    s32 spawnPos;
    s32 endState;
    u32 slot;
    u8 variant;
    s16 *tblPtr;

    offsetTbl = D_80011030;
    tblPtr = offsetTbl.v;

    if (((u8 *)pWork)[0x14D] == 1) {
        posBase = *(s32 *)((u8 *)pWork + 0x198);
        spawnVec[0] = 0x78;
        spawnVec[1] = 0x4B0;
        variant = (u16)gPlayerStatus >> 0xF;
        spawnVec[2] = 0;
        spawnPos = posBase + 0x7AC;
        espCall(0x01002000, 0, spawnPos, spawnVec);

        slot = espCall(0x020C0A00, *(s16 *)((u8 *)pWork + 0x76), spawnPos, spawnVec) & 0xFF;
        if (slot < 0xFFU) {
            s32 __repair_branch_off_0;
            __repair_branch_off_0 = slot * 0x7C;
            *(s8 *)((u8 *)D_800D8CF8 + __repair_branch_off_0) = -0xA;
            *(s16 *)((u8 *)D_800D8CFC + __repair_branch_off_0) = *(s16 *)((s32)tblPtr + (((variant & 0xFF) * 3) << 1));
            *(s16 *)((u8 *)D_800D8CFE + __repair_branch_off_0) = 0x258;
            *(s16 *)((u8 *)D_800D8D00 + __repair_branch_off_0) = 0;
        }

        slot = espCall(0x020C0A00, *(s16 *)((u8 *)pWork + 0x76), spawnPos, spawnVec) & 0xFF;
        if (slot < 0xFFU) {
            s32 __repair_branch_off_1;
            __repair_branch_off_1 = slot * 0x7C;
            *(s8 *)((u8 *)D_800D8CF8 + __repair_branch_off_1) = -0x14;
            *(s16 *)((u8 *)D_800D8CFC + __repair_branch_off_1) = *(s16 *)((s32)tblPtr + (((variant & 0xFF) * 3) << 1) + 2);
            *(s16 *)((u8 *)D_800D8CFE + __repair_branch_off_1) = 0x190;
            *(s16 *)((u8 *)D_800D8D00 + __repair_branch_off_1) = 0x64;
        }

        slot = espCall(0x020C0A00, *(s16 *)((u8 *)pWork + 0x76), spawnPos, spawnVec) & 0xFF;
        if (slot < 0xFFU) {
            s32 __repair_branch_off_2;
            __repair_branch_off_2 = slot * 0x7C;
            *(s8 *)((u8 *)D_800D8CF8 + __repair_branch_off_2) = -0x14;
            *(s16 *)((u8 *)D_800D8CFC + __repair_branch_off_2) = *(s16 *)((s32)tblPtr + (((variant & 0xFF) * 3) << 1) + 2);
            *(s16 *)((u8 *)D_800D8CFE + __repair_branch_off_2) = 0x190;
            *(s16 *)((u8 *)D_800D8D00 + __repair_branch_off_2) = -0x64;
        }

        slot = espCall(0x020C0A00, *(s16 *)((u8 *)pWork + 0x76), spawnPos, spawnVec) & 0xFF;
        if (slot < 0xFFU) {
            s32 __repair_branch_off_3;
            __repair_branch_off_3 = slot * 0x7C;
            *(s8 *)((u8 *)D_800D8CF8 + __repair_branch_off_3) = -0x28;
            *(s16 *)((u8 *)D_800D8CFC + __repair_branch_off_3) = *(s16 *)((s32)tblPtr + (((variant & 0xFF) * 3) << 1) + 4);
            *(s16 *)((u8 *)D_800D8CFE + __repair_branch_off_3) = 0xFA;
            *(s16 *)((u8 *)D_800D8D00 + __repair_branch_off_3) = 0x32;
        }

        slot = espCall(0x020C0A00, *(s16 *)((u8 *)pWork + 0x76), spawnPos, spawnVec) & 0xFF;
        if (slot < 0xFFU) {
            s32 __repair_branch_off_4;
            __repair_branch_off_4 = slot * 0x7C;
            *(s8 *)((u8 *)D_800D8CF8 + __repair_branch_off_4) = -0x28;
            *(s16 *)((u8 *)D_800D8CFC + __repair_branch_off_4) = *(s16 *)((s32)tblPtr + (((variant & 0xFF) * 3) << 1) + 4);
            *(s16 *)((u8 *)D_800D8CFE + __repair_branch_off_4) = 0xFA;
            *(s16 *)((u8 *)D_800D8D00 + __repair_branch_off_4) = -0x32;
        }
    }

    if ((((u8 *)pWork)[0x14D] == 8) && (checkEquippedItemUsable(*(u16 *)((u8 *)pWork + 0x10E) & 0xFFF) == 0)) {
        *(s16 *)((u8 *)pWork + 6) = 1;
        *(s32 *)((u8 *)pWork + 0x144) = 0;
        *(s16 *)((u8 *)pWork + 0x148) = 0;
    }

    endState = 0xA;
    if (((u8 *)pWork)[0x14C] == 0xC) {
        endState = 9;
    }
    if (((u8 *)pWork)[0x14D] == endState) {
        espResetWeaponPartState(pWork);
        padVibSet0(3, 0);
        padVibSet1(5, 0x96, 0x11);
    }

    if (*(s32 *)(*(s32 *)((u8 *)pWork + 0x178)) & 0x100000) {
        stageSoundEffect((*(s32 *)(*(s32 *)((u8 *)pWork + 0x178)) & 0xF0000) | 0x01000001, (u8 *)pWork + 0x38);
    }
}
