/* identical to espGroundHitUpdate in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

void padVibSet0(s32, s32);
void padVibFadeSet(s32, s32, s32, s32);
void *checkEntityHit(s32 *, s32, s32);
s32 scaCheckCollision(s32 *, s32, s32, s32);
s32 getGroundHeight(s16, s16);
void soundEffect(s32, s32 *);

extern void (*gEspRoutineTable[])(void);
extern s32 gScaCollisionFlg;
extern void *gEspWork;

/**
 * Per-frame ground/collision update for the current ESP work entry: samples the ground height and,
 * when the entry is above the floor, runs its ground-hit routine. Otherwise it checks SCA collision
 * and nearby entities (playing an impact sound and setting up the hit effect), selects the ground or
 * collision routine from the collision flag, and caches the last ground height in the entry (0x14).
 */
void espGroundHitUpdate(void) {
    s32 pos[3];
    s32 height;
    s32 soundId;
    s32 routineOfs;
    s32 routineOfs2;
    void *pHit;

    pos[0] = (s32) M2C_FIELD(gEspWork, s16 *, 0x34);
    pos[1] = (s32) M2C_FIELD(gEspWork, s16 *, 0x36);
    pos[2] = (s32) M2C_FIELD(gEspWork, s16 *, 0x38);
    height = getGroundHeight(M2C_FIELD(gEspWork, s16 *, 0x34), M2C_FIELD(gEspWork, s16 *, 0x38));
    if (height != 0) {
        if (height < M2C_FIELD(gEspWork, s16 *, 0x36)) {
            routineOfs = M2C_FIELD(gEspWork, u8 *, 2) * 4;
            goto block_11;
        }
        goto block_4;
    }
block_4:
    height = scaCheckCollision(pos, 2, 0x2000, 0);
    pHit = checkEntityHit(pos, 0x1F4, 5);
    if (pHit != NULL) {
        soundId = 0x03060000;
        if (M2C_FIELD(pHit, s32 *, 0) & 0x2000) {
            soundId = 0x03160000;
        }
        soundEffect(soundId | 1, pos);
        if ((u8) M2C_FIELD(pHit, u8 *, 8) < 0x10U) {
            padVibSet0(8, 0);
            padVibFadeSet(0xE, 0xB4, 0x3C, 0);
        }
    } else {
        if (height < pos[1]) {
            routineOfs = M2C_FIELD(gEspWork, u8 *, 2) * 4;
block_11:
            ((void (*)(void)) * ((s32 *)((s8 *)gEspRoutineTable + routineOfs)))();
            return;
        }
        if (gScaCollisionFlg != 0) {
            if (height != M2C_FIELD(gEspWork, s32 *, 0x14)) {
                routineOfs2 = M2C_FIELD(gEspWork, u8 *, 2) * 4;
            } else {
                routineOfs2 = M2C_FIELD(gEspWork, u8 *, 3) * 4;
            }
            ((void (*)(void)) * ((s32 *)((s8 *)gEspRoutineTable + routineOfs2)))();
        }
        M2C_FIELD(gEspWork, s32 *, 0x14) = height;
    }
}
