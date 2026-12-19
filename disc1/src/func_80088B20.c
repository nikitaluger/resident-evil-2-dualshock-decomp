extern u8 *gCdReg0;
extern u8 gCdIntrReadyStatus[];
extern s32 gCdResultTable;
extern s32 D_800C3D48;
extern void (*gCdCallbackSync)(u8 arg0, s32 *arg1);
extern void (*gCdCallbackReady)(u8 arg0, s32 *arg1);
s32 CdInterrupt(void);

void func_80088B20(void) {
    s32 temp_v0;
    u8 temp_s2;
    u8 *s1ptr;
    u8 *s3ptr;

    s1ptr = gCdIntrReadyStatus;
    s3ptr = s1ptr - 1;
    temp_s2 = *gCdReg0 & 3;
    while ((temp_v0 = CdInterrupt()) != 0) {
        if (temp_v0 & 4) {
            if (gCdCallbackReady != NULL) {
                gCdCallbackReady(*s1ptr, &D_800C3D48);
            }
        }
        if (((temp_v0 & 2) != 0) && (gCdCallbackSync != NULL)) {
            gCdCallbackSync(*s3ptr, &gCdResultTable);
        }
    }
    *gCdReg0 = temp_s2;
}
