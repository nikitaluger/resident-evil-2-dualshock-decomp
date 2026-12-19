extern s32 D_800C3D98[];
extern s8 D_800C3D9C;
extern s32 D_800C3DA8[];
extern s8 D_800C3DAC;
extern void (*D_800DCCAC)(s32 arg0, u8 *arg1);
void func_80089C2C(s32 arg0);
void func_8008C8D8(void);
void cdResultCopy(u8 *arg0, u8 *arg1);

void func_8008AD6C(s32 arg0_in, u8 *arg1) {
    s32 arg0;
    s32 *p;
    u8 *var_a0;
    arg0 = arg0_in;

    if ((arg0 & 0xFF) == 5) {
        if (*arg1 & 0x10) {
            func_80089C2C(5);
            func_8008C8D8();
        }
    }
    if ((arg0 & 0xFF) != 4) {
        if ((arg0 & 0xFF) < 5) {
            if ((arg0 & 0xFF) == 1) {
                goto block_9;
            }
        } else if ((arg0 & 0xFF) == 5) {
block_9:
            p = &D_800C3D98;
            var_a0 = (u8 *)p + 5;
            *p = 1;
            D_800C3D9C = arg0;
            cdResultCopy(var_a0, arg1);
        }
    } else {
        p = &D_800C3DA8;
        var_a0 = (u8 *)p + 5;
        *p = 1;
        D_800C3DAC = arg0;
        cdResultCopy(var_a0, arg1);
    }
    if (D_800DCCAC != NULL) {
        D_800DCCAC(arg0 & 0xFF, arg1);
    }
}
