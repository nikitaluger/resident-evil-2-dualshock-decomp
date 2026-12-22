/* identical to func_800479D8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u16 gActorClimbFlag[];
u32 advanceAnimationFrame(u8 *, u32, u32, u32);
s32 checkEquipItemSlot(void);
s32 soundEffect(s32, void *);
s32 checkItemAvailable(s32);
extern s16 g_aimOffsetTable[];
extern u16 pad1Trigger;
extern s32 gKeyTrigger;
extern s32 gSysFlag;
extern s32 gItemHaveFlags;
typedef struct { s16 h[5]; } T10;
/**
 * Player aim/weapon action update: it looks up the aim-direction offset for the current aim flags,
 * initialises the weapon position on the first frame, and handles the aim, ready and cancel button
 * flags (setting the action sub-state or playing the fire sound). arg3 carries the remapped button
 * flags, and the animation is advanced at the end.
 */
void updatePlayerAim(u8 *arg0, u32 arg1, u32 arg2, s32 arg3) {
    s16 aimOffsets[5];
    u16 aimDir;
    u16 *aimTablePtr;
    s32 weaponId;
    aimTablePtr = (u16 *)&g_aimOffsetTable[0];
    *(T10 *)&aimOffsets[0] = *(T10 *)&g_aimOffsetTable[0];
    aimDir = *(u16 *)&arg0[0x154] >> 0xD;
    if (arg0[7] == 0) {
        arg0[7] = 1U;
        *(s32 *)&arg0[0x14C] = (s32) (aimOffsets[aimDir] + 0x70000);
        *gActorClimbFlag |= 0x18;
    }
    if (!(arg3 & 0x100)) {
        *(s16 *)&arg0[6] = 3;
        return;
    }
    weaponId = *(u16 *)&arg0[0x10E] & 0xFFF;
    if ((weaponId != 0xE) && (weaponId != 0x12)) {
        if (arg3 & 0x10) {
            if (!(*(u16 *)&arg0[0x154] & 0x8000)) {
                arg0[7] = 0U;
                *(u16 *)&arg0[0x154] = (u16) ((*(u16 *)&arg0[0x154] & 0x1FFF) | 0x8000);
                return;
            }
        }
        if (arg3 & 0x20) {
            if (!(*(u16 *)&arg0[0x154] & 0x2000)) {
                arg0[7] = 0U;
                *(u16 *)&arg0[0x154] = (u16) ((*(u16 *)&arg0[0x154] & 0x1FFF) | 0x2000);
                return;
            }
        }
        if (!(arg3 & 0x30) && !(*(u16 *)&arg0[0x154] & 0x4000)) {
            arg0[7] = 0U;
            *(u16 *)&arg0[0x154] = (u16) ((*(u16 *)&arg0[0x154] & 0x1FFF) | 0x4000);
            return;
        }
    }
    if (!(gItemHaveFlags & 1)) {
        if ((gSysFlag & 0x840) != 0x840) {
            if (pad1Trigger & 4) {
                *(s16 *)&arg0[6] = 5;
            }
        }
    }
    if ((arg3 & 0x40) != 0) {
        if (checkItemAvailable(*(u16 *)&arg0[0x10E] & 0xFFF) != 0) {
            *(s16 *)&arg0[6] = 2;
            return;
        }
        if (gKeyTrigger & 0x40) {
            if (checkEquipItemSlot() != 0) {
                *(s16 *)&arg0[6] = 4;
            } else {
                soundEffect(0x01010001, arg0 + 0x38);
            }
        }
    }
    if (arg3 & 8) {
        *(u16 *)&arg0[0x76] = (u16) (*(u16 *)&arg0[0x76] - 0x40);
    }
    if (arg3 & 2) {
        *(u16 *)&arg0[0x76] = (u16) (*(u16 *)&arg0[0x76] + 0x40);
    }
    advanceAnimationFrame(arg0, arg1, arg2, 0x200U);
}
