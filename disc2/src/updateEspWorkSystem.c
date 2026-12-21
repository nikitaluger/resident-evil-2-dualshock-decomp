/* identical to updateEspWorkSystem in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct ESP_WORK {
    u8 Routine_0;
    u8 Routine_1;
    u8 pad02[0x16];
    u16 Be_flg;
    u8 OwnerId;
    u8 pad1B;
    u8 WorkKind;
    u8 pad1D[0x5F];
} ESP_WORK;

typedef struct EspWorkBeFlgSlot {
    u16 Be_flg;
    u8 pad[122];
} EspWorkBeFlgSlot;

extern ESP_WORK gEspWorkArray[];
extern EspWorkBeFlgSlot D_800D8CC0[];
extern ESP_WORK *gEspWork;
extern s32 gSystemFlags;
extern void (*gEspRoutineTable[])(void);
void stepEspWorkMotion(s32 arg0);

/**
 * Runs all ESP work slots each frame. With the system filter flag set, it first dispatches active
 * slots of selected work kinds and clears orphaned entries whose owner slot is inactive, then
 * initializes flagged slots and steps active motion. Without the flag, it processes every active slot
 * in the same two-pass order.
 */
void updateEspWorkSystem(void) {
    ESP_WORK *nextEsp;
    ESP_WORK *nextEsp2;
    ESP_WORK *nextEsp3;
    ESP_WORK *nextEsp4;
    s32 workKind;
    s32 workKind2;
    s32 kindValue;
    s32 kindValue2;
    u8 ownerId;
    u8 ownerId2;
    u8 *espEnd;
    register ESP_WORK *espBase;
    ESP_WORK *esp;

    espBase = gEspWorkArray;
    espEnd = (u8 *)espBase + 0x2E80;
    if (gSystemFlags & 0x10000000) {
        gEspWork = espBase;
        do {
            kindValue = gEspWork->WorkKind;
            workKind = kindValue & 0xFF;
            if (((workKind == 0x1A) || (workKind == 0x1C) || (workKind == 0x28) || ((u32)(kindValue - 0x15) < 2U) || (workKind == 1))) {
                esp = gEspWork;
                if (esp->Be_flg & 0x8000) {
                    ownerId = esp->OwnerId;
                    if ((ownerId != 0) && (D_800D8CC0[ownerId].Be_flg == 0)) {
                        esp->Routine_1 = 0;
                        esp->Routine_0 = 0;
                        esp->Be_flg = 0;
                    }
                    gEspRoutineTable[gEspWork->Routine_0]();
                }
            }
            nextEsp = (ESP_WORK *)((u8 *)gEspWork + 0x7C);
            gEspWork = nextEsp;
        } while ((u32)nextEsp < (u32)espEnd);
        gEspWork = espBase;
        do {
            kindValue2 = gEspWork->WorkKind;
            workKind2 = kindValue2 & 0xFF;
            if ((workKind2 == 0x1A) || (workKind2 == 0x1C) || (workKind2 == 0x28) || ((u32)(kindValue2 - 0x15) < 2U)) {
                esp = gEspWork;
                if (esp->Be_flg & 0x4000) {
                    esp->Be_flg = 0xA003;
                    gEspRoutineTable[esp->Routine_0]();
                }
                if (gEspWork->Be_flg & 0x8000) {
                    stepEspWorkMotion(0);
                }
            }
            nextEsp2 = (ESP_WORK *)((u8 *)gEspWork + 0x7C);
            gEspWork = nextEsp2;
        } while ((u32)nextEsp2 < (u32)espEnd);
    } else {
        gEspWork = espBase;
        do {
            esp = gEspWork;
            if (esp->Be_flg & 0x8000) {
                ownerId2 = esp->OwnerId;
                if ((ownerId2 != 0) && (D_800D8CC0[ownerId2].Be_flg == 0)) {
                    esp->Routine_1 = 0;
                    esp->Routine_0 = 0;
                    esp->Be_flg = 0;
                }
                gEspRoutineTable[gEspWork->Routine_0]();
            }
            nextEsp3 = (ESP_WORK *)((u8 *)gEspWork + 0x7C);
            gEspWork = nextEsp3;
        } while ((u32)nextEsp3 < (u32)espEnd);
        gEspWork = espBase;
        do {
            ESP_WORK *espInit;
            espInit = gEspWork;
            if (espInit->Be_flg & 0x4000) {
                espInit->Be_flg = 0xA003;
                gEspRoutineTable[espInit->Routine_0]();
            }
            if (gEspWork->Be_flg & 0x8000) {
                stepEspWorkMotion(0);
            }
            nextEsp4 = (ESP_WORK *)((u8 *)gEspWork + 0x7C);
            gEspWork = nextEsp4;
        } while ((u32)nextEsp4 < (u32)espEnd);
    }
}
