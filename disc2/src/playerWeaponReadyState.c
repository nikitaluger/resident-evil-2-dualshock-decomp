/* identical to func_8004362C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u16 gActorClimbFlag[];
typedef struct {
    s32 m0;
    s32 m4;
    s16 m8;
} S10;

extern S10 D_80011024;
extern u16 pad1Trigger;
extern s32 gKeyTrigger;
extern s32 gSysFlag;
extern s32 gGameStatusFlag[];
extern s32 gItemHaveFlags;
s32 checkEquipItemSlot();

s32 checkItemAvailable(s32);
void soundEffect(s32, void *);

/**
 * Handles the player's weapon-ready state: initializes aim-mode data, toggles
 * aim direction modes from input, handles fire/confirm transitions and turning,
 * then advances the weapon animation.
 */
void playerWeaponReadyState(u8 *player, u32 animData, u32 animGroup, s32 inputFlags) {
    S10 sp10;
    
    u32 aimMode;
    u16 *tablePtr;
u16 *__repair_phase_var_a1;
    

    tablePtr = (u16 *)&D_80011024;
    {
        typedef struct { s16 h[5]; } _P10;
        *(_P10 *)&sp10 = *(_P10 *)tablePtr;
    }
    aimMode = *(u16 *)(((u8 *)player) + 0x154) >> 13;
    if (((u8 *)player)[7] == 0) {
        ((u8 *)player)[7] = 1;
        __repair_phase_var_a1 = gActorClimbFlag;
        *(s32 *)(((u8 *)player) + 0x14C) = (s32)(((s16 *)&sp10)[aimMode] + 0x70000);
        aimMode = *__repair_phase_var_a1 | 0x18;
        *__repair_phase_var_a1 = aimMode;
        if ((*(u16 *)(((u8 *)player) + 0x10E) & 0xFFF) == 1) {
            *__repair_phase_var_a1 = aimMode & 0xFFEF;
        }
    }
    if ((inputFlags & 0x100) == 0) {
        *(s16 *)(((u8 *)player) + 6) = 3;
        return;
    }
    if ((*(u16 *)(((u8 *)player) + 0x10E) & 0xFFF) != 0x11) {
        if ((inputFlags & 0x10) != 0) {
            if (!(*(u16 *)(((u8 *)player) + 0x154) & 0x8000)) {
                ((u8 *)player)[7] = 0;
                *(u16 *)(((u8 *)player) + 0x154) = (*(u16 *)(((u8 *)player) + 0x154) & 0x1FFF) | 0x8000;
                return;
            }
        }
        if ((inputFlags & 0x20) != 0) {
            if (!(*(u16 *)(((u8 *)player) + 0x154) & 0x2000)) {
                ((u8 *)player)[7] = 0;
                *(u16 *)(((u8 *)player) + 0x154) = (*(u16 *)(((u8 *)player) + 0x154) & 0x1FFF) | 0x2000;
                return;
            }
        }
        if (((inputFlags & 0x30) == 0) && !(*(u16 *)(((u8 *)player) + 0x154) & 0x4000)) {
            ((u8 *)player)[7] = 0;
            *(u16 *)(((u8 *)player) + 0x154) = (*(u16 *)(((u8 *)player) + 0x154) & 0x1FFF) | 0x4000;
            return;
        }
    } else {
        gGameStatusFlag[0] |= 0x40000;
    }
    if (!(gItemHaveFlags & 1)) {
        if ((gSysFlag & 0x840) != 0x840) {
            if (pad1Trigger & 4) {
                *(s16 *)(((u8 *)player) + 6) = 5;
            }
        }
    }
    if ((inputFlags & 0x40) != 0) {
        if (checkItemAvailable(*(u16 *)(((u8 *)player) + 0x10E) & 0xFFF) != 0) {
            *(s16 *)(((u8 *)player) + 6) = 2;
            return;
        }
        if (gKeyTrigger & 0x40) {
            if (checkEquipItemSlot() != 0) {
                if ((u32)((*(u16 *)(((u8 *)player) + 0x10E) & 0xFFF) - 9) >= 3U) {
                    *(s16 *)(((u8 *)player) + 6) = 4;
                } else {
                    soundEffect(0x01010001, ((u8 *)player) + 0x38);
                }
            } else {
                soundEffect(0x01010001, ((u8 *)player) + 0x38);
            }
        }
    }
    if ((inputFlags & 8) != 0) {
        *(u16 *)(((u8 *)player) + 0x76) = *(u16 *)(((u8 *)player) + 0x76) - 0x40;
    }
    if ((inputFlags & 2) != 0) {
        *(u16 *)(((u8 *)player) + 0x76) = *(u16 *)(((u8 *)player) + 0x76) + 0x40;
    }
    advanceAnimationFrame(player, animData, animGroup, 0x200U);
}
