typedef struct {
    s32 m0;
    s32 m4;
    s16 m8;
} S10;

extern S10 D_80011024;
extern u16 gPadTrigger1;
extern s32 gKeyTrigger;
extern s32 gSystemFlg;
extern s32 gGameStatusFlags[];
extern s32 gEventFlags;
s32 hasMixItemInInventory();

s32 checkEquippedItemUsable(s32);
void stageSoundEffect(s32, void *);

/* Updates a player action state: initializes per-action parameters, handles directional/trigger transitions, ammo/sound checks, aim rotation adjustments, then advances the motion sequence. */ void updatePlayerActionState(u8 *work, u32 motionArg1, u32 motionArg2, s32 flags) {
    S10 sp10;
    
    u32 actionIdx;
    u16 *tablePtr;
u16 *__repair_phase_var_a1;
    

    tablePtr = (u16 *)&D_80011024;
    {
        typedef struct { s16 h[5]; } _P10;
        *(_P10 *)&sp10 = *(_P10 *)tablePtr;
    }
    actionIdx = *(u16 *)(((u8 *)work) + 0x154) >> 13;
    if (((u8 *)work)[7] == 0) {
        ((u8 *)work)[7] = 1;
        __repair_phase_var_a1 = Room_player_flg;
        *(s32 *)(((u8 *)work) + 0x14C) = (s32)(((s16 *)&sp10)[actionIdx] + 0x70000);
        actionIdx = *__repair_phase_var_a1 | 0x18;
        *__repair_phase_var_a1 = actionIdx;
        if ((*(u16 *)(((u8 *)work) + 0x10E) & 0xFFF) == 1) {
            *__repair_phase_var_a1 = actionIdx & 0xFFEF;
        }
    }
    if ((flags & 0x100) == 0) {
        *(s16 *)(((u8 *)work) + 6) = 3;
        return;
    }
    if ((*(u16 *)(((u8 *)work) + 0x10E) & 0xFFF) != 0x11) {
        if ((flags & 0x10) != 0) {
            if (!(*(u16 *)(((u8 *)work) + 0x154) & 0x8000)) {
                ((u8 *)work)[7] = 0;
                *(u16 *)(((u8 *)work) + 0x154) = (*(u16 *)(((u8 *)work) + 0x154) & 0x1FFF) | 0x8000;
                return;
            }
        }
        if ((flags & 0x20) != 0) {
            if (!(*(u16 *)(((u8 *)work) + 0x154) & 0x2000)) {
                ((u8 *)work)[7] = 0;
                *(u16 *)(((u8 *)work) + 0x154) = (*(u16 *)(((u8 *)work) + 0x154) & 0x1FFF) | 0x2000;
                return;
            }
        }
        if (((flags & 0x30) == 0) && !(*(u16 *)(((u8 *)work) + 0x154) & 0x4000)) {
            ((u8 *)work)[7] = 0;
            *(u16 *)(((u8 *)work) + 0x154) = (*(u16 *)(((u8 *)work) + 0x154) & 0x1FFF) | 0x4000;
            return;
        }
    } else {
        gGameStatusFlags[0] |= 0x40000;
    }
    if (!(gEventFlags & 1)) {
        if ((gSystemFlg & 0x840) != 0x840) {
            if (gPadTrigger1 & 4) {
                *(s16 *)(((u8 *)work) + 6) = 5;
            }
        }
    }
    if ((flags & 0x40) != 0) {
        if (checkEquippedItemUsable(*(u16 *)(((u8 *)work) + 0x10E) & 0xFFF) != 0) {
            *(s16 *)(((u8 *)work) + 6) = 2;
            return;
        }
        if (gKeyTrigger & 0x40) {
            if (hasMixItemInInventory() != 0) {
                if ((u32)((*(u16 *)(((u8 *)work) + 0x10E) & 0xFFF) - 9) >= 3U) {
                    *(s16 *)(((u8 *)work) + 6) = 4;
                } else {
                    stageSoundEffect(0x01010001, ((u8 *)work) + 0x38);
                }
            } else {
                stageSoundEffect(0x01010001, ((u8 *)work) + 0x38);
            }
        }
    }
    if ((flags & 8) != 0) {
        *(u16 *)(((u8 *)work) + 0x76) = *(u16 *)(((u8 *)work) + 0x76) - 0x40;
    }
    if ((flags & 2) != 0) {
        *(u16 *)(((u8 *)work) + 0x76) = *(u16 *)(((u8 *)work) + 0x76) + 0x40;
    }
    updateMotionSequence(work, motionArg1, motionArg2, 0x200U);
}
