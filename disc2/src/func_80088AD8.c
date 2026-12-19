/* identical to func_80088B20 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 *D_800AD070;
extern u8 D_800AD089[];
extern s32 D_800C3CF8;
extern s32 D_800C3D00;
extern void (*D_800ACDA8)(u8 arg0, s32 *arg1);
extern void (*D_800ACDAC)(u8 arg0, s32 *arg1);
s32 func_800873E4(void);

void func_80088AD8(void) {
    s32 temp_v0;
    u8 temp_s2;
    u8 *s1ptr;
    u8 *s3ptr;

    s1ptr = D_800AD089;
    s3ptr = s1ptr - 1;
    temp_s2 = *D_800AD070 & 3;
    while ((temp_v0 = func_800873E4()) != 0) {
        if (temp_v0 & 4) {
            if (D_800ACDAC != NULL) {
                D_800ACDAC(*s1ptr, &D_800C3D00);
            }
        }
        if (((temp_v0 & 2) != 0) && (D_800ACDA8 != NULL)) {
            D_800ACDA8(*s3ptr, &D_800C3CF8);
        }
    }
    *D_800AD070 = temp_s2;
}
