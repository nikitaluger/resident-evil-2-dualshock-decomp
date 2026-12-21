/* identical to func_8008AD6C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 D_800C3D50[];
extern s8 D_800C3D54;
extern s32 D_800C3D60[];
extern s8 D_800C3D64;
extern void (*D_800DCC64)(s32 arg0, u8 *arg1);
void execCommandQueue(s32 arg0);
void func_8008C890(void);
void copy8(u8 *arg0, u8 *arg1);

/* CD command dispatcher: for commands 1/5 stores command code + 8 data bytes in the primary CD command slot (with command 5 + 0x10 flag also executing the queue), for command 4 in the secondary slot, then invokes the CD command callback. Part of the CD driver. */ void cdEnqueueCommand(s32 cmd, u8 *arg1) {
    s32 arg0;
    s32 *p;
    u8 *var_a0;
    arg0 = cmd;

    if ((arg0 & 0xFF) == 5) {
        if (*arg1 & 0x10) {
            execCommandQueue(5);
            func_8008C890();
        }
    }
    if ((arg0 & 0xFF) != 4) {
        if ((arg0 & 0xFF) < 5) {
            if ((arg0 & 0xFF) == 1) {
                goto block_9;
            }
        } else if ((arg0 & 0xFF) == 5) {
block_9:
            p = &D_800C3D50;
            var_a0 = (u8 *)p + 5;
            *p = 1;
            D_800C3D54 = arg0;
            copy8(var_a0, arg1);
        }
    } else {
        p = &D_800C3D60;
        var_a0 = (u8 *)p + 5;
        *p = 1;
        D_800C3D64 = arg0;
        copy8(var_a0, arg1);
    }
    if (D_800DCC64 != NULL) {
        D_800DCC64(arg0 & 0xFF, arg1);
    }
}
