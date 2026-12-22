typedef struct {
    u8 pad000[6];
    u16 routine23;          /* 0x06: Routine_2/Routine_3 as one halfword */
    u8 pad008[0x30];        /* 0x08 */
    u8 pos[0x3E];           /* 0x38: 3D sound position passed to stageSoundEffect */
    u16 dirY;               /* 0x76: facing angle, turned by the left/right input */
    u8 pad078[0x96];        /* 0x78 */
    u16 weaponType;         /* 0x10E: equipped weapon id (low 12 bits) */
    u8 pad110[0x3C];        /* 0x110 */
    s32 move;               /* 0x14C: Move_no/Move_cnt/Hokan_flg/Mplay_flg */
    u8 pad150[4];           /* 0x150 */
    u16 statusFlg;          /* 0x154: player status flags */
} PlayerWork;

typedef struct { s16 h[5]; } T10;

extern s16 pl_aim_motion_tbl[];
extern u16 gPadTrigger1;
extern s32 gKeyTrigger;
extern s32 gSystemFlg;
extern s32 gEventFlags;

u32 updateMotionSequence(u8 *arg0, u32 arg1, u32 arg2, u32 arg3);
s32 hasMixItemInInventory(void);
s32 stageSoundEffect(s32, void *);
s32 checkEquippedItemUsable(s32);

/**
 * Updates the player's weapon-aim ready state: initializes the aim motion,
 * exits when aim is released, switches aim direction, handles trigger/ammo
 * checks and dry-fire feedback, turns the player, and advances the motion.
 */
void updatePlayerWeaponAimReady(PlayerWork *pEm, u32 motionParam1, u32 motionParam2, s32 inputFlags) {
    s16 aimMotions[5];
    u16 idx;

    *(T10 *)&aimMotions[0] = *(T10 *)&pl_aim_motion_tbl[0];
    idx = pEm->statusFlg >> 0xD;
    if (((u8 *)pEm)[7] == 0) {
        ((u8 *)pEm)[7] = 1U;
        pEm->move = (s32)(aimMotions[idx] + 0x70000);
        *Room_player_flg |= 0x18;
    }
    if (!(inputFlags & 0x100)) {
        pEm->routine23 = 3;
        return;
    }
    if ((pEm->weaponType & 0xFFF) != 0xE && (pEm->weaponType & 0xFFF) != 0x12) {
        if (inputFlags & 0x10) {
            if (!(pEm->statusFlg & 0x8000)) {
                ((u8 *)pEm)[7] = 0U;
                pEm->statusFlg = (pEm->statusFlg & 0x1FFF) | 0x8000;
                return;
            }
        }
        if (inputFlags & 0x20) {
            if (!(pEm->statusFlg & 0x2000)) {
                ((u8 *)pEm)[7] = 0U;
                pEm->statusFlg = (pEm->statusFlg & 0x1FFF) | 0x2000;
                return;
            }
        }
        if (!(inputFlags & 0x30) && !(pEm->statusFlg & 0x4000)) {
            ((u8 *)pEm)[7] = 0U;
            pEm->statusFlg = (pEm->statusFlg & 0x1FFF) | 0x4000;
            return;
        }
    }
    if (!(gEventFlags & 1)) {
        if ((gSystemFlg & 0x840) != 0x840) {
            if (gPadTrigger1 & 4) {
                pEm->routine23 = 5;
            }
        }
    }
    if ((inputFlags & 0x40) != 0) {
        if (checkEquippedItemUsable(pEm->weaponType & 0xFFF) != 0) {
            pEm->routine23 = 2;
            return;
        }
        if (gKeyTrigger & 0x40) {
            if (hasMixItemInInventory() != 0) {
                pEm->routine23 = 4;
            } else {
                stageSoundEffect(0x01010001, pEm->pos);
            }
        }
    }
    if (inputFlags & 8) {
        pEm->dirY = (u16)(pEm->dirY - 0x40);
    }
    if (inputFlags & 2) {
        pEm->dirY = (u16)(pEm->dirY + 0x40);
    }
    updateMotionSequence((u8 *)pEm, motionParam1, motionParam2, 0x200U);
}
