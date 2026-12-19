typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;

#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))

void padVibSet0(s32, s32);
void padVibFadeSet(s32, s32, s32, s32);
void *findHitEntity(s32 *, s32, s32);
s32 scaCheckFloor(s32 *, s32, s32, s32);
s32 scaCheckWaterHeight(s16, s16);
void stageSoundEffect(s32, s32 *);

extern void (*gEspRoutines[])(void);
extern s32 gScaCollisionFlags;
extern void *gEspCurrent;

/**
 * Updates an ESP effect each frame by probing the ground under it. If the floor is below the effect it
 * dispatches the current ESP routine; otherwise it runs a wider floor check, spawns an impact sound
 * and pad vibration when something is hit, and otherwise switches to the hit or idle routine and
 * remembers the floor height.
 */
void espGroundHitUpdate(void) {
    s32 pos[3];
    s32 floorY;
    s32 soundCode;
    s32 routineOfs;
    s32 nextRoutineOfs;
    void *hitEnt;

    pos[0] = (s32) M2C_FIELD(gEspCurrent, s16 *, 0x34);
    pos[1] = (s32) M2C_FIELD(gEspCurrent, s16 *, 0x36);
    pos[2] = (s32) M2C_FIELD(gEspCurrent, s16 *, 0x38);
    floorY = scaCheckWaterHeight(M2C_FIELD(gEspCurrent, s16 *, 0x34), M2C_FIELD(gEspCurrent, s16 *, 0x38));
    if (floorY != 0) {
        if (floorY < M2C_FIELD(gEspCurrent, s16 *, 0x36)) {
            routineOfs = M2C_FIELD(gEspCurrent, u8 *, 2) * 4;
            goto block_11;
        }
        goto block_4;
    }
block_4:
    floorY = scaCheckFloor(pos, 2, 0x2000, 0);
    hitEnt = findHitEntity(pos, 0x1F4, 5);
    if (hitEnt != NULL) {
        soundCode = 0x03060000;
        if (M2C_FIELD(hitEnt, s32 *, 0) & 0x2000) {
            soundCode = 0x03160000;
        }
        stageSoundEffect(soundCode | 1, pos);
        if ((u8) M2C_FIELD(hitEnt, u8 *, 8) < 0x10U) {
            padVibSet0(8, 0);
            padVibFadeSet(0xE, 0xB4, 0x3C, 0);
        }
    } else {
        if (floorY < pos[1]) {
            routineOfs = M2C_FIELD(gEspCurrent, u8 *, 2) * 4;
block_11:
            ((void (*)(void)) * ((s32 *)((s8 *)gEspRoutines + routineOfs)))();
            return;
        }
        if (gScaCollisionFlags != 0) {
            if (floorY != M2C_FIELD(gEspCurrent, s32 *, 0x14)) {
                nextRoutineOfs = M2C_FIELD(gEspCurrent, u8 *, 2) * 4;
            } else {
                nextRoutineOfs = M2C_FIELD(gEspCurrent, u8 *, 3) * 4;
            }
            ((void (*)(void)) * ((s32 *)((s8 *)gEspRoutines + nextRoutineOfs)))();
        }
        M2C_FIELD(gEspCurrent, s32 *, 0x14) = floorY;
    }
}
