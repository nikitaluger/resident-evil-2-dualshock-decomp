/* identical to func_80044B44 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct { s16 v[6]; } S16_6;

extern S16_6 D_80011030;
extern u16 gPlayerStatusFlg;
extern s8 D_800D8CB0[];
extern s16 D_800D8CB4[];
extern s16 D_800D8CB6[];
extern s16 D_800D8CB8[];

void clearEntityAttackState(void *);
s32 espCall(s32, s16, s32, s16 *);
void padVibSet0(s32, s32);
void padVibSet1(s32, s32, s32);
void soundEffect(s32, void *);
s32 checkItemAvailable(s32);

/**
 * Spawns enemy ESP effects and triggers hit/sound reactions at specific animation frames during this
 * enemy's attack sequence.
 */
void spawnFrameTriggeredEnemyEffects(void *arg0) {
    s16 sp10[3];
    S16_6 tbl;
    s32 temp_s1;
    s32 adj;
    s32 var_a0;
    u32 idx;
    u8 temp_s2;
    s16 *p;

    tbl = D_80011030;
    p = tbl.v;

    if (((u8 *)arg0)[0x14D] == 1) {
        temp_s1 = *(s32 *)((u8 *)arg0 + 0x198);
        sp10[0] = 0x78;
        sp10[1] = 0x4B0;
        temp_s2 = (u16)gPlayerStatusFlg >> 0xF;
        sp10[2] = 0;
        adj = temp_s1 + 0x7AC;
        espCall(0x01002000, 0, adj, sp10);

        idx = espCall(0x020C0A00, *(s16 *)((u8 *)arg0 + 0x76), adj, sp10) & 0xFF;
        if (idx < 0xFFU) {
            s32 __repair_branch_off_0;
            __repair_branch_off_0 = idx * 0x7C;
            *(s8 *)((u8 *)D_800D8CB0 + __repair_branch_off_0) = -0xA;
            *(s16 *)((u8 *)D_800D8CB4 + __repair_branch_off_0) = *(s16 *)((s32)p + (((temp_s2 & 0xFF) * 3) << 1));
            *(s16 *)((u8 *)D_800D8CB6 + __repair_branch_off_0) = 0x258;
            *(s16 *)((u8 *)D_800D8CB8 + __repair_branch_off_0) = 0;
        }

        idx = espCall(0x020C0A00, *(s16 *)((u8 *)arg0 + 0x76), adj, sp10) & 0xFF;
        if (idx < 0xFFU) {
            s32 __repair_branch_off_1;
            __repair_branch_off_1 = idx * 0x7C;
            *(s8 *)((u8 *)D_800D8CB0 + __repair_branch_off_1) = -0x14;
            *(s16 *)((u8 *)D_800D8CB4 + __repair_branch_off_1) = *(s16 *)((s32)p + (((temp_s2 & 0xFF) * 3) << 1) + 2);
            *(s16 *)((u8 *)D_800D8CB6 + __repair_branch_off_1) = 0x190;
            *(s16 *)((u8 *)D_800D8CB8 + __repair_branch_off_1) = 0x64;
        }

        idx = espCall(0x020C0A00, *(s16 *)((u8 *)arg0 + 0x76), adj, sp10) & 0xFF;
        if (idx < 0xFFU) {
            s32 __repair_branch_off_2;
            __repair_branch_off_2 = idx * 0x7C;
            *(s8 *)((u8 *)D_800D8CB0 + __repair_branch_off_2) = -0x14;
            *(s16 *)((u8 *)D_800D8CB4 + __repair_branch_off_2) = *(s16 *)((s32)p + (((temp_s2 & 0xFF) * 3) << 1) + 2);
            *(s16 *)((u8 *)D_800D8CB6 + __repair_branch_off_2) = 0x190;
            *(s16 *)((u8 *)D_800D8CB8 + __repair_branch_off_2) = -0x64;
        }

        idx = espCall(0x020C0A00, *(s16 *)((u8 *)arg0 + 0x76), adj, sp10) & 0xFF;
        if (idx < 0xFFU) {
            s32 __repair_branch_off_3;
            __repair_branch_off_3 = idx * 0x7C;
            *(s8 *)((u8 *)D_800D8CB0 + __repair_branch_off_3) = -0x28;
            *(s16 *)((u8 *)D_800D8CB4 + __repair_branch_off_3) = *(s16 *)((s32)p + (((temp_s2 & 0xFF) * 3) << 1) + 4);
            *(s16 *)((u8 *)D_800D8CB6 + __repair_branch_off_3) = 0xFA;
            *(s16 *)((u8 *)D_800D8CB8 + __repair_branch_off_3) = 0x32;
        }

        idx = espCall(0x020C0A00, *(s16 *)((u8 *)arg0 + 0x76), adj, sp10) & 0xFF;
        if (idx < 0xFFU) {
            s32 __repair_branch_off_4;
            __repair_branch_off_4 = idx * 0x7C;
            *(s8 *)((u8 *)D_800D8CB0 + __repair_branch_off_4) = -0x28;
            *(s16 *)((u8 *)D_800D8CB4 + __repair_branch_off_4) = *(s16 *)((s32)p + (((temp_s2 & 0xFF) * 3) << 1) + 4);
            *(s16 *)((u8 *)D_800D8CB6 + __repair_branch_off_4) = 0xFA;
            *(s16 *)((u8 *)D_800D8CB8 + __repair_branch_off_4) = -0x32;
        }
    }

    if ((((u8 *)arg0)[0x14D] == 8) && (checkItemAvailable(*(u16 *)((u8 *)arg0 + 0x10E) & 0xFFF) == 0)) {
        *(s16 *)((u8 *)arg0 + 6) = 1;
        *(s32 *)((u8 *)arg0 + 0x144) = 0;
        *(s16 *)((u8 *)arg0 + 0x148) = 0;
    }

    var_a0 = 0xA;
    if (((u8 *)arg0)[0x14C] == 0xC) {
        var_a0 = 9;
    }
    if (((u8 *)arg0)[0x14D] == var_a0) {
        clearEntityAttackState(arg0);
        padVibSet0(3, 0);
        padVibSet1(5, 0x96, 0x11);
    }

    if (*(s32 *)(*(s32 *)((u8 *)arg0 + 0x178)) & 0x100000) {
        soundEffect((*(s32 *)(*(s32 *)((u8 *)arg0 + 0x178)) & 0xF0000) | 0x01000001, (u8 *)arg0 + 0x38);
    }
}
