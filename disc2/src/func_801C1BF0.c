/* identical to func_801C1BF0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
u32 func_8002959C(u8 *arg0, u32 arg1, u32 arg2, u32 arg3);
extern void *D_800CFDCC;
extern void *D_800CE2E8;

void func_801C1BF0(void) {
    u8 *p;
    u8 *q;
    u32 i;
    s32 state8;
    s32 state6;

    p = (u8 *)D_800CFDCC;
    q = p + 6;
    for (i = 0; i < 4; i++) {
        D_800CE2E8 = (void *)p;
        state8 = *(u8 *)(q + 2);
        switch (state8) {
        case 0:
            switch (q[0]) {
            case 0:
                *(vs32 *)(q + 0x146) = 0;
                *(vu16 *)(q + 0x152) = 0;
                q[0] = 1;
            case 1:
                if (func_8002959C(p, *(vu32 *)(q + 0x102), *(vu32 *)(q + 0x176), 0x200) != 0) {
                    *(vs32 *)(q + 0x146) = 1;
                    q[0] = 2;
                }
                break;
            case 2:
                func_8002959C(p, *(vu32 *)(q + 0x102), *(vu32 *)(q + 0x176), 0x200);
                break;
            case 3:
                if (func_8002959C(p, *(vu32 *)(q + 0x102), *(vu32 *)(q + 0x176), 0x200) != 0) {
                    q[0] = 4;
                }
                break;
            case 4:
                break;
            }
            break;
        case 1:
            switch (q[0]) {
            case 0:
                *(vs32 *)(q + 0x146) = 0;
                *(vu16 *)(q + 0x152) = 0;
                q[0] = 1;
            case 1:
                if (func_8002959C(p, *(vu32 *)(q + 0x102), *(vu32 *)(q + 0x176), 0x200) != 0) {
                    *(vs32 *)(q + 0x146) = 1;
                    q[0] = 2;
                }
                break;
            case 2:
                func_8002959C(p, *(vu32 *)(q + 0x102), *(vu32 *)(q + 0x176), 0x200);
                break;
            case 3:
                if (func_8002959C(p, *(vu32 *)(q + 0x102), *(vu32 *)(q + 0x176), 0x200) != 0) {
                    q[0] = 4;
                }
                break;
            case 4:
                break;
            }
            break;
        case 14:
            state6 = q[0];
            if (state6 != 1) {
                if (state6 < 2) {
                if (state6 == 0) {
                    func_8002959C(p, *(vu32 *)(q + 0x102), *(vu32 *)(q + 0x176), 0x200);
                }
            }
            } else {
                if (func_8002959C(p, *(vu32 *)(q + 0x102), *(vu32 *)(q + 0x176), 0x200) != 0) {
                    q[0] = 2;
                }
            }
            break;
        case 11:
            switch (q[0]) {
            case 0:
                *(vs32 *)(q + 0x146) = 0;
                *(vu16 *)(q + 0x152) = 0;
                q[0] = 1;
            case 1:
                if (func_8002959C(p, *(vu32 *)(q + 0x102), *(vu32 *)(q + 0x176), 0x200) != 0) {
                    *(vs32 *)(q + 0x146) = 1;
                    q[0] = 2;
                }
                break;
            case 2:
                func_8002959C(p, *(vu32 *)(q + 0x102), *(vu32 *)(q + 0x176), 0x200);
                break;
            case 3:
                if (func_8002959C(p, *(vu32 *)(q + 0x102), *(vu32 *)(q + 0x176), 0x200) != 0) {
                    q[0] = 4;
                }
                break;
            case 4:
                break;
            }
            break;
        }
        q += 0x248;
        p += 0x248;
    }
}
