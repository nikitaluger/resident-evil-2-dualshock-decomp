void RotMatrix(void *arg0, void *arg1);
void setLookAtViewMatrix(void *arg0, void *arg1);
void setGeomOffset(s32 arg0, s32 arg1);
void setGeomScreen(s32 arg0);
void func_80027434(void *arg0, void *arg1, s32 arg2, void *arg3);
extern u8 checkMemoryCardFormat[];

void func_801C1A58(u8 *arg0, u8 *arg1) {
    u8 *var_s0;
    u8 *temp_a1;
    u8 var_s2;
    u8 temp_v0;
    s32 _pad[12];

    (void)_pad;
    var_s0 = arg1;
    RotMatrix(arg0 + 0x74, arg0 + 0x24);
    temp_a1 = checkMemoryCardFormat + 0x18;
    setLookAtViewMatrix(temp_a1 + 4, temp_a1 + 0x14);
    setGeomOffset(0xA0, 0x78);
    setGeomScreen(0x12C);
    var_s2 = *(u8 *)(arg0 + 0x107);
    loop_0: {
        s32 temp_a2 = *(s32 *)var_s0;
        if (temp_a2 & 1) {
            func_80027434(arg0, var_s0, temp_a2, var_s0 + 0x48);
        }
        var_s0 += 0xAC;
    } if ((--var_s2 & 0xFF) != 0) { goto loop_0; }
}
