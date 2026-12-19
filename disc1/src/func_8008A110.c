void func_80089AB4(void *arg0);
void func_8008B0DC(s32 arg0);
void func_8008B0EC(s32 arg0);
void func_8008B0FC(s32 arg0);
s32 func_8008BD30(void);
void func_8008AE68(void);
extern s32 D_800C3D88;
extern s8 D_800C3D8C;
extern char D_800C3D8D[];
extern s32 D_800C3D98;
extern s8 D_800C3D9C;
extern char D_800C3D9D[];
extern s32 D_800C3DA8;
extern s8 D_800C3DAC;
extern char D_800C3DAD[];
extern char gDsQueue[];
extern s32 gDsQueueHead;
extern s32 gDsQueueCurrent;
extern s32 gDsQueueCount;
extern char gDsResultRing[];
extern s32 D_800C3F04;
extern s32 D_800DCCA8;
extern s32 D_800DCCAC;
extern void dsCQCallback(void);
extern void func_8008ACC4(void);
extern void func_8008AD6C(void);

s32 func_8008A110(void) {
    char *var_s0;
    s32 var_s1;
    s32 var_v0_2;
    s32 var_v1;

    if (func_8008BD30() != 0) {
        return 0;
    }
    var_v1 = 0;
    D_800DCCA8 = 0;
    D_800DCCAC = 0;
    D_800C3DA8 = 0;
    D_800C3D98 = 0;
    D_800C3D88 = 0;
    D_800C3DAC = 0;
    D_800C3D9C = 0;
    D_800C3D8C = 0;
    do {
        D_800C3D8D[var_v1] = 0;
        D_800C3D9D[var_v1] = 0;
        D_800C3DAD[var_v1] = 0;
        var_v1 += 1;
    } while (var_v1 < 8);
    var_s1 = 0;
    var_s0 = gDsQueue;
    do {
        func_80089AB4(var_s0);
        var_s1 += 1;
        var_s0 += 0x18;
    } while (var_s1 < 8);
    var_v0_2 = 0x70;
    gDsQueueCurrent = 0;
    gDsQueueHead = 0;
    gDsQueueCount = 0;
    do {
        *(s32 *)(gDsResultRing + var_v0_2) = 0;
        var_v0_2 -= 0x10;
    } while (var_v0_2 >= 0);
    D_800C3F04 = 0;
    func_8008AE68();
    func_8008B0EC((s32)dsCQCallback);
    func_8008B0FC((s32)func_8008AD6C);
    func_8008B0DC((s32)func_8008ACC4);
    return 1;
}
