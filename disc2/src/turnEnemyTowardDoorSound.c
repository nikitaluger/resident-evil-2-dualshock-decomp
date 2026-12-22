/* Position of the last door sound an enemy should react to (X at +0, Z at +8). */
typedef struct DoorSoundPos {
    s32 x;   /* 0x00: world X */
    s32 y;   /* 0x04 */
    s32 z;   /* 0x08: world Z */
} DoorSoundPos;

extern DoorSoundPos doorSoundPos;

s32 getTurnDirection(void *enemyWork, s32 targetX, s32 targetZ, s32 turnRate);
void turnTowardPoint(void *enemyWork, s32 targetX, s32 targetZ, s32 turnStep);

/* Enemy work as seen by this routine: only the routine index is touched directly. */
typedef struct EnemyRoutineWork {
    s32 pad00;    /* 0x00 */
    s32 routine;  /* 0x04: current routine/state index */
} EnemyRoutineWork;

/**
 * Points an enemy at the last heard door sound.  When the enemy already faces
 * that position its routine index is advanced to 1; otherwise its yaw is stepped
 * toward the sound by up to 0x50 angle units per call.
 */
void turnEnemyTowardDoorSound(EnemyRoutineWork *enemyWork) {
    if (getTurnDirection(enemyWork, doorSoundPos.x, doorSoundPos.z, 0x50) == 0) {
        enemyWork->routine = 1;
        return;
    }
    turnTowardPoint(enemyWork, doorSoundPos.x, doorSoundPos.z, 0x50);
}

