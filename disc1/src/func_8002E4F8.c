/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 gTmdCopyBuffer;
extern s32 D_800D5220;
extern s32 D_800D5BE0;
extern s32 gPacketBuffer;
extern s32 D_800EA248;
extern s32 D_800EAE38;

typedef struct {
    char pad0[0x1A4];
    void *m1A4;
} Rec_func_8002E4F8_arg0;
typedef struct {
    char pad0[0x76C];
    s32 m76C;
    s32 m770;
    s32 m774;
    s32 m778;
} Rec_func_8002E4F8_temp_v0;

s32 func_8002E4F8(void *arg0, s32 arg1) {
    void *temp_v0;

    temp_v0 = (((Rec_func_8002E4F8_arg0 *) arg0)->m1A4);
    gTmdCopyBuffer = arg1;
    arg1 += 0x3000;
    gPacketBuffer = arg1;
    D_800D5220 = (((Rec_func_8002E4F8_temp_v0 *) temp_v0)->m76C);
    D_800EA248 = (((Rec_func_8002E4F8_temp_v0 *) temp_v0)->m770);
    D_800D5BE0 = (((Rec_func_8002E4F8_temp_v0 *) temp_v0)->m774);
    D_800EAE38 = (((Rec_func_8002E4F8_temp_v0 *) temp_v0)->m778);
    return arg1 + 0x2200;
}



