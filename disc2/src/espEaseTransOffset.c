typedef struct {
    u8 Routine0;
    u8 Routine1;
    u8 unk02;
    u8 unk03;
    u16 Transx;
    u16 Transy;
    u8 pad8[0x13];
    u8 Padd0;
} ESP_WORK;

extern ESP_WORK *gEspWork;

/**
 * Eases the ESP effect's transition offset each frame: during the first 20
 * frames the X offset shrinks by 5% and the Y offset grows by 9%; after that
 * the X offset shrinks by 0.5% and the Y offset grows by 1% per frame.
 */
void espEaseTransOffset(void) {
    if ((s8) gEspWork->Padd0 < 0x14) {
        u16 transX;
        u16 transY;
        s32 transXi;

        transX = gEspWork->Transx;
        transXi = transX;
        gEspWork->Transx = (u16) (transX - transXi / 0x14);
        transY = gEspWork->Transy;
        gEspWork->Transy = (u16) (transY + transY * 0x5A / 1000);
        gEspWork->Padd0++;
    } else {
        u16 transX;
        u16 transY;
        s32 transXi;
        s32 transYi;

        transX = gEspWork->Transx;
        transXi = transX;
        gEspWork->Transx = (u16) (transX - transXi / 200);
        transY = gEspWork->Transy;
        transYi = transY;
        gEspWork->Transy = (u16) (transY + transYi / 100);
    }
}
