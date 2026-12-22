typedef struct {
    u8 pad0[2];
    u8 Free0;
    u16 unk4;
    u16 unk6;
    u8 pad8[0x13];
    s8 Age;
    u8 pad1C[2];
    u8 Type;
    u8 pad1F[0x15];
    s16 Pos_x;
    s16 Pos_y;
    s16 Pos_z;
} ESP_WORK;

extern ESP_WORK *gEspCurrent;
extern void (*gEspRoutines[])();
extern u8 gPlayerHitFlags[];
extern s16 gPlayerPoison;
extern s8 gPlayerPoisonDown;
extern u8 gEnemy1HitFlag[];

s32 findHitEntity(s32 *arg0, s32 arg1, s32 arg2);
void padVibSet0(s32 arg0, s32 arg1);
void padVibFadeSet(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

/**
 * Per-frame update of the current ESP effect. Takes the effect's position, looks for
 * an entity within range and, on a hit, triggers hit feedback (pad vibration and
 * optional sound/flag timers) before dispatching the effect's current routine.
 * Without a hit it ages the effect: up to 20 frames the size grows by ~3.8% per
 * frame, and a speed term grows by speed/200 every frame.
 */
void updateEspEffect(void) {
    s32 pos[3];
    s32 oldSize;
    s32 unused;
    u8 *hitEnt;
    ESP_WORK *esp;

    pos[0] = gEspCurrent->Pos_x;
    pos[1] = gEspCurrent->Pos_y;
    pos[2] = gEspCurrent->Pos_z;
    hitEnt = (u8 *) findHitEntity(pos, 0x320, 0x14);
    if (hitEnt != NULL) {
        if (hitEnt[8] < 0x10) {
            if (gEspCurrent->Type & 8) {
                gPlayerPoison = 0x1518;
                gPlayerPoisonDown = 0x1E;
                gPlayerHitFlags[0] |= 0x80;
            }
            padVibSet0(8, 0);
            padVibFadeSet(0xE, 0xB4, 0x3C, 0);
        } else if (gEspCurrent->Type & 8) {
            gEnemy1HitFlag[0] |= 1;
        }
        gEspRoutines[gEspCurrent->Free0]();
        return;
    }
    esp = gEspCurrent;
    if (esp->Age < 0x14) {
        oldSize = esp->unk4;
        esp->Age = *(volatile u8 *) &esp->Age + 1;
        esp->unk4 = oldSize + ((oldSize & 0xFFFF) * 0x26) / 1000;
    } else {
        esp->unk4 = esp->unk4;
    }
    {
        u16 speed;
        s32 speedStep;
        speed = gEspCurrent->unk6;
        speedStep = speed;
        gEspCurrent->unk6 = speed + speedStep / 200;
    }
}
