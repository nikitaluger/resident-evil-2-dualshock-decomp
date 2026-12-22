/* identical to func_80061150 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u16 gActorClimbFlag[];
extern u8 gEnemyAiIndex[];
extern void (*gEnemyAiRoutineTable[])(u8 *, s32);
extern u8 gItemEventState[];
extern s32 doorSoundPos;
extern s32 gPlayerPosZ;
extern u8 gEspHitFlags;
extern u8 *gNearestEnemy;

s32 getTurnDirection(u8 *pEm, s32 Vec_x, s32 Vec_z, s16 Add_dir);
s32 isFacingAwayFrom(void *arg0, void *arg1);

void enemyAiDecideChaseAction(u8 *arg0) {
    s32 turnDir;
    s32 ratio;
    s32 action;
    u16 dist;
    u8 *pTarget;

    if (arg0[6] == 0) {
        *(s8 *)(arg0 + 0x151) = 0;
        ratio = (*(s16 *)(arg0 + 0x156) << 0xC) / *(s16 *)(arg0 + 0x162);
        if (gEspHitFlags & 1) {
            *(s8 *)(arg0 + 0x151) = 1;
        }
        if (ratio < 0x7D0) {
            *(s8 *)(arg0 + 0x151) = 1;
        }
        if (ratio < 0x320) {
            *(s8 *)(arg0 + 0x151) = 2;
        }
    }
    pTarget = gNearestEnemy;
    if ((pTarget != NULL) && (gActorClimbFlag[0] & 1)) {
        gEnemyAiRoutineTable[gEnemyAiIndex[pTarget[8]]](arg0, *(u16 *)(arg0 + 0x10E));
    }
    turnDir = getTurnDirection(arg0, *(s16 *)(arg0 + 0x218), *(s16 *)(arg0 + 0x21A), 0x400);
    if (*(u16 *)(arg0 + 0x21C) & 0x8000) {
        action = 0xC01;
        if (turnDir == 0) {
            action = 0x101;
        }
        *(s32 *)(arg0 + 4) = action;
    } else if (((*(u16 *)(arg0 + 0x10E) & 0xF) == 0xA) && (*(u16 *)(arg0 + 0x21E) >= 0x1F5U)) {
        action = 0xC01;
        if (turnDir == 0) {
            action = 0x101;
        }
        *(s32 *)(arg0 + 4) = action;
    } else {
        dist = *(u16 *)(arg0 + 0x21E);
        if (dist >= 0xBB9U) {
            action = 0xC01;
            if (turnDir == 0) {
                action = 0x101;
            }
            *(s32 *)(arg0 + 4) = action;
        } else if (dist >= 0x1771U) {
            action = 0xD01;
            if (turnDir == 0) {
                action = 0x201;
            }
            *(s32 *)(arg0 + 4) = action;
        } else if (((u32) *(u32 *)(arg0 + 0x1F0) < 0xFA0U) && (gItemEventState[0] == 2) && (isFacingAwayFrom(arg0, &gItemEventState[-5]) == 0) && (getTurnDirection(arg0, doorSoundPos, gPlayerPosZ, 0x200) == 0)) {
            action = 0x301;
            *(s32 *)(arg0 + 4) = action;
        } else if (((u32) *(u32 *)(arg0 + 0x1F0) < 0x3E8U) && (gItemEventState[0] == 1) && (isFacingAwayFrom(arg0, &gItemEventState[-5]) == 0) && (getTurnDirection(arg0, doorSoundPos, gPlayerPosZ, 0x200) == 0)) {
            action = 0x301;
            *(s32 *)(arg0 + 4) = action;
        }
    }
}
