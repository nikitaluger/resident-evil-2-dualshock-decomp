s32 scaGetFloorY(void *pSca);
s32 scaGetLowestFloorY(void *pSca);
extern s32 gGameStatusFlag[];

/* Partial view of the player work used while starting a ledge climb. */
typedef struct PlLedgeWork {
    /* 0x00 */ s32 flags;
    /* 0x04 */ u8 subMode;
    /* 0x05 */ s8 action;
    /* 0x06 */ s8 motionFrame;
    /* 0x07 */ u8 pad_07[0x7D];
    /* 0x84 */ s32 x;
    /* 0x88 */ u8 pad_88[4];
    /* 0x8C */ s32 z;
    /* 0x90 */ u8 pad_90[0xC8];
    /* 0x158 */ s16 angle;
    /* 0x15A */ s16 climbCount;
    /* 0x15C */ u8 pad_15C[0xE];
    /* 0x16A */ s8 turnFlag;
} PlLedgeWork;

/**
 * Starts a ledge climb when the player is inside the SCA ledge rectangle: sets
 * the climb action and motion, snaps the player to the ledge edge on the axis
 * the ledge runs along, faces them toward it and records the climb height.
 * Returns 1 when the climb was set up, or 0 when the player is outside.
 */
s32 plSetupLedgeClimb(PlLedgeWork *pPl, s32 radius, ScaArea *pSca) {
    u32 climbLevel;
    u32 flags;

    flags = pSca->type >> 4;
    if ((flags & 2) != 0) {
        /* Z-aligned ledge: the Z extent gets the larger margins. */
        if ((u32) (pPl->x - 250 - pSca->x) > (u32) (pSca->w - 500)) {
            return 0;
        }
        if ((u32) (pPl->z + 650 - pSca->z) > (u32) (pSca->d + 1300)) {
            return 0;
        }
    } else {
        if ((u32) (pPl->z - 250 - pSca->z) > (u32) (pSca->d - 500)) {
            return 0;
        }
        if ((u32) (pPl->x + 650 - pSca->x) > (u32) (pSca->w + 1300)) {
            return 0;
        }
    }

    climbLevel = (scaGetFloorY(pSca) - scaGetLowestFloorY(pSca)) / -1800;

    pPl->action = 7;
    if (pPl->subMode == 4) {
        pPl->action = 26;
    }
    pPl->motionFrame = 0;
    pPl->climbCount = climbLevel - 1;
    pPl->turnFlag = 0;

    if ((flags & 2) != 0) {
        if ((pPl->z - pSca->z) < (s32) ((u16) pSca->d >> 1)) {
            pPl->angle = 0xC00;
            if ((flags & 1) != 0) {
                pPl->turnFlag = 1;
            }
            pPl->z = pSca->z - radius;
        } else {
            pPl->angle = 0x400;
            if ((flags & 1) == 0) {
                pPl->turnFlag = 1;
            }
            pPl->z = pSca->z + pSca->d + radius;
        }
    } else {
        if ((pPl->x - pSca->x) < (s32) ((u16) pSca->w >> 1)) {
            pPl->angle = 0;
            if ((flags & 1) != 0) {
                pPl->turnFlag = 1;
            }
            pPl->x = pSca->x - radius;
        } else {
            pPl->angle = 0x800;
            if ((flags & 1) == 0) {
                pPl->turnFlag = 1;
            }
            pPl->x = pSca->x + pSca->w + radius;
        }
    }
    pPl->flags |= 8;
    gGameStatusFlag[0] |= 0x40;
    return 1;
}
