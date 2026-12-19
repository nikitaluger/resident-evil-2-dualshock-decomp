/* identical to func_80021D24 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern ESP_WORK *D_800DCB88;

void func_80021D24(void) {
    if ((s8) D_800DCB88->Padd0 < 0x14) {
        u16 tx;
        u16 ty;
        s32 qx;

        tx = D_800DCB88->Transx;
        qx = tx;
        D_800DCB88->Transx = (u16) (tx - qx / 0x14);
        ty = D_800DCB88->Transy;
        D_800DCB88->Transy = (u16) (ty + ty * 0x5A / 1000);
        D_800DCB88->Padd0++;
    } else {
        u16 tx;
        u16 ty;
        s32 qx;
        s32 qy;

        tx = D_800DCB88->Transx;
        qx = tx;
        D_800DCB88->Transx = (u16) (tx - qx / 200);
        ty = D_800DCB88->Transy;
        qy = ty;
        D_800DCB88->Transy = (u16) (ty + qy / 100);
    }
}
