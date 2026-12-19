/* identical to func_80032450 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void func_800333E0(u32 arg0);
void func_8007CE28(s32 arg0, s32 arg1, s32 arg2);
void func_80090680(void *arg0, s32 arg1);
void func_80090358(s32 arg0);
u32 func_80032D04(u32 arg0);
void func_800329A0(void);
void func_8002C324(s32 arg0);
void func_8002BDA8(u32 arg0, u32 arg1);

extern u8 D_80010AE0;
extern u8 D_80010AE8;
extern s32 D_800CE2E4[];
extern u8 D_800D41F2;
extern u16 D_800D75EA;
extern u16 D_800D75EC;
extern u16 D_800D7636;
extern u8 D_800D7628[];
extern u8 D_800D7638;
extern u8 D_800D763D;
extern u8 D_800D763E;
extern u16 D_800D7640;

typedef struct {
    s16 v[4];
} S32450Pkt;

void func_8003246C(void) {
    S32450Pkt sp10;
    S32450Pkt sp18;
    u8 *pWork;
    s32 temp_v0;
    s32 var_v0;
    u8 var_v0_2;

    pWork = D_800D7628;
    sp10 = *(S32450Pkt *)&D_80010AE0;
    sp18 = *(S32450Pkt *)&D_80010AE8;
    if (D_800D75EA & 8) {
        func_800333E0(D_800D7636);
        func_8007CE28(0, 0, 1);
        if (D_800D75EC == 1) {
            if (D_800D75EA & 4) {
                *(s32 *)&sp10.v[2] = 0xF000A0;
                func_80090680(&sp10, (D_800CE2E4[0] + 0xF) & ~0xF);
                D_800CE2E4[0] += 0x12C10;
                func_80090680(&sp18, (D_800CE2E4[0] + 0xF) & ~0xF);
                D_800CE2E4[0] += 0x3C10;
            } else {
                func_80090680(&sp10, (D_800CE2E4[0] + 0xF) & ~0xF);
                D_800CE2E4[0] += 0x25810;
            }
            func_80090358(0);
        }
        if (func_80032D04(D_800D41F2) != 0) {
            func_800329A0();
            pWork[0x15] = 1;
            pWork[0x10] = pWork[0x10] + 2;
            return;
        }
        pWork[0x15] = 0;
        *(s16 *)(pWork + 0x18) = 0;
        pWork[0x10] = pWork[0x10] + 1;
        return;
    }
    if (D_800D763E != 0) {
        func_800329A0();
        D_800D7638 += 2;
    } else {
        func_800333E0(D_800D7636);
        func_8007CE28(0, 0, 1);
        if (func_80032D04(D_800D41F2) != 0) {
            func_800329A0();
            D_800D763D = 1;
            D_800D7638 += 2;
        } else {
            D_800D763D = 0;
            if (D_800D75EA & 1) {
                func_8002C324(0);
                func_8002BDA8(1, 0);
            }
            D_800D7640 = 0;
            D_800D7638 += 1;
        }
    }
}
