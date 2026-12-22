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

extern ESP_WORK *gEspCurrent;
extern void (*gEspRoutines[])();
extern u8 gIdentityMatrix[];
extern u8 gPlayerHitFlags[];
extern s16 gPlayerPoison;
extern s8 gPlayerPoisonDown;
extern u8 gEnemy1HitFlag[];
extern s32 gScaCollisionFlags;

void *findHitEntity(s32 *, s32, s32);
s32 scaCheckWaterHeight(s16, s16);
s32 scaCheckFloor(s32 *, s32, s32, s32);
s32 spawnEspEffect(s32, s32, u8 *, void *);
void padVibSet0(s32, s32);
void padVibFadeSet(s32, s32, s32, s32);

/**
 * Updates a projectile ESP each frame: if it hits a player/entity, triggers hit feedback (vibration
 * and optional sound/flags) then dispatches the ESP state; otherwise checks ground/floor collision,
 * spawns an impact effect when blocked, or tracks floor height and dispatches the appropriate state.
 */
void espProjectileHitUpdate(void) {
    s32 pos[3];
    s32 floorY;
    u8 *hitEnt;
    u8 nextState;

    pos[0] = gEspCurrent->Pos_x;
    pos[1] = gEspCurrent->Pos_y;
    pos[2] = gEspCurrent->Pos_z;
    hitEnt = (u8 *) findHitEntity(pos, 600, 0x14);
    if (hitEnt != NULL) {
        if (hitEnt[8] < 0x10) {
            if ((gEspCurrent->Type & 8) != 0) {
                gPlayerHitFlags[0] |= 0x80;
                gPlayerPoison = 0x1518;
                gPlayerPoisonDown = 0x1E;
            }
            padVibSet0(8, 0);
            padVibFadeSet(0xE, 0xB4, 0x3C, 0);
        } else if ((gEspCurrent->Type & 8) != 0) {
            gEnemy1HitFlag[0] |= 1;
        }
        gEspRoutines[gEspCurrent->Free0]();
    } else {
        floorY = scaCheckWaterHeight(gEspCurrent->Pos_x, gEspCurrent->Pos_z);
        if ((floorY != 0) && (floorY < gEspCurrent->Pos_y)) {
            spawnEspEffect(0x030F2800, 0, gIdentityMatrix, &gEspCurrent->Pos_x);
            gEspRoutines[gEspCurrent->Free0]();
        } else {
            pos[0] = gEspCurrent->Pos_x;
            pos[1] = gEspCurrent->Pos_y + 700;
            pos[2] = gEspCurrent->Pos_z;
            floorY = scaCheckFloor(pos, 2, 0x2000, 0);
            if (pos[1] > floorY) {
                spawnEspEffect(0x030F2800, 0, gIdentityMatrix, &gEspCurrent->Pos_x);
                gEspRoutines[gEspCurrent->Free0]();
            } else {
                if (gScaCollisionFlags != 0) {
                    nextState = (floorY != gEspCurrent->unk14) ? gEspCurrent->Free0 : gEspCurrent->Free1;
                    gEspRoutines[nextState]();
                }
                gEspCurrent->unk14 = floorY;
            }
        }
    }
}
