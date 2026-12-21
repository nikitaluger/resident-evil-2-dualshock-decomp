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

extern ESP_WORK *gEspCurrent;

/**
 * Eases the current ESP effect's translation offsets over time: for the first
 * 20 ticks it quickly shrinks Transx and grows Transy, then applies a slower
 * decay/growth, incrementing Padd0 as the phase counter.
 */
void espEaseTransOffset(void) {
    if ((s8) gEspCurrent->Padd0 < 0x14) {
        u16 tx;
        u16 ty;
        s32 qx;

        tx = gEspCurrent->Transx;
        qx = tx;
        gEspCurrent->Transx = (u16) (tx - qx / 0x14);
        ty = gEspCurrent->Transy;
        gEspCurrent->Transy = (u16) (ty + ty * 0x5A / 1000);
        gEspCurrent->Padd0++;
    } else {
        u16 tx;
        u16 ty;
        s32 qx;
        s32 qy;

        tx = gEspCurrent->Transx;
        qx = tx;
        gEspCurrent->Transx = (u16) (tx - qx / 200);
        ty = gEspCurrent->Transy;
        qy = ty;
        gEspCurrent->Transy = (u16) (ty + qy / 100);
    }
}
