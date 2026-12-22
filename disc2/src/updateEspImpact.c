/* identical to updateEspImpact in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    u8 Routine0;
    u8 Routine1;
    u8 Free0;
    u8 Free1;
    u8 pad4[0x10];
    s32 unk14;
    u8 pad18[6];
    u8 Type;
    u8 pad1F;
    u8 pad20[0x14];
    s16 Pos_x;
    s16 Pos_y;
    s16 Pos_z;
} ESP_WORK;

extern ESP_WORK *gEspWork;
extern void (*gEspRoutineTable[])();
extern u8 gIdentityMatrix[];
extern u8 gPlayerDamageCnt[];
extern s16 gPlayerDamageFlag;
extern s8 gEspHitTimer;
extern u8 gEspHitFlags[];
extern s32 gScaCollisionFlg;

void *checkEntityHit(s32 *, s32, s32);
s32 getGroundHeight(s16, s16);
s32 scaCheckCollision(s32 *, s32, s32, s32);
s32 spawnEsp(s32, s32, u8 *, void *);
void padVibSet0(s32, s32);
void padVibFadeSet(s32, s32, s32, s32);

/**
 * Impact handler for the current ESP effect sprite: tests its position against actors, and otherwise
 * against the room ground and ceiling, triggering the hit reaction or spawning an impact effect when
 * it lands. Dispatches the next ESP routine, using the alternate routine when the ground height did
 * not change.
 */
void updateEspImpact(void) {
    s32 pos[3];
    s32 groundY;
    u8 *hitEnt;
    u8 routineIdx;

    pos[0] = gEspWork->Pos_x;
    pos[1] = gEspWork->Pos_y;
    pos[2] = gEspWork->Pos_z;
    hitEnt = (u8 *) checkEntityHit(pos, 600, 0x14);
    if (hitEnt != NULL) {
        if (hitEnt[8] < 0x10) {
            if ((gEspWork->Type & 8) != 0) {
                gPlayerDamageCnt[0] |= 0x80;
                gPlayerDamageFlag = 0x1518;
                gEspHitTimer = 0x1E;
            }
            padVibSet0(8, 0);
            padVibFadeSet(0xE, 0xB4, 0x3C, 0);
        } else if ((gEspWork->Type & 8) != 0) {
            gEspHitFlags[0] |= 1;
        }
        gEspRoutineTable[gEspWork->Free0]();
    } else {
        groundY = getGroundHeight(gEspWork->Pos_x, gEspWork->Pos_z);
        if ((groundY != 0) && (groundY < gEspWork->Pos_y)) {
            spawnEsp(0x030F2800, 0, gIdentityMatrix, &gEspWork->Pos_x);
            gEspRoutineTable[gEspWork->Free0]();
        } else {
            pos[0] = gEspWork->Pos_x;
            pos[1] = gEspWork->Pos_y + 700;
            pos[2] = gEspWork->Pos_z;
            groundY = scaCheckCollision(pos, 2, 0x2000, 0);
            if (pos[1] > groundY) {
                spawnEsp(0x030F2800, 0, gIdentityMatrix, &gEspWork->Pos_x);
                gEspRoutineTable[gEspWork->Free0]();
            } else {
                if (gScaCollisionFlg != 0) {
                    routineIdx = (groundY != gEspWork->unk14) ? gEspWork->Free0 : gEspWork->Free1;
                    gEspRoutineTable[routineIdx]();
                }
                gEspWork->unk14 = groundY;
            }
        }
    }
}
