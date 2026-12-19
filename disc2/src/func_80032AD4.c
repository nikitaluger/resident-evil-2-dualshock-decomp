/* identical to func_80032AB8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct { s16 f0; s16 f2; s16 f4; s16 f6; } Rect8;
void func_8009061C(Rect8 *arg0, s32 arg1);
void func_80090358(s32 arg0);
s32 func_8002BDA8(s32 arg0, s32 arg1);
extern Rect8 D_80010AE0;
extern Rect8 D_80010AE8;
extern s32 D_800CE2E4[];
extern s32 D_800CFB2C[];
extern u16 D_800D75EA;
extern u16 D_800D75EC;
extern u8 D_800D7628[];
extern u8 D_800D763F;
extern s8 D_800DFBD3;

void func_80032AD4(void) {
    Rect8 first;
    Rect8 second;
    u8 *p7670;
    s32 temp;

    first = D_80010AE0;
    second = D_80010AE8;
    p7670 = D_800D7628;
    if (D_800D75EA & 8) {
        if (D_800D75EC != 0) {
            switch (D_800D763F) {
            case 0:
                if (D_800D75EA & 4) {
s32 __repair_branch_temp_0;

                    s32 *pCE = &D_800CE2E4[0];
                    __repair_branch_temp_0 = (*pCE - 0x3C10 + 0xF) & ~0xF;
                    *pCE -= 0x3C10;
                    func_8009061C(&second, __repair_branch_temp_0);
                    __repair_branch_temp_0 = *pCE + 0xFFFED3F0;
                    *(s32 *)&first.f4 = 0xF000A0;
                    *pCE = __repair_branch_temp_0;
                    func_8009061C(&first, (__repair_branch_temp_0 + 0xF) & ~0xF);
                    func_80090358(0);
                    func_8002BDA8(0, 0);
                    D_800DFBD3 = 1;
                } else {
s32 __repair_branch_temp_1;

                    __repair_branch_temp_1 = D_800CE2E4[0] + 0xFFFDA7F0;
                    D_800CE2E4[0] = __repair_branch_temp_1;
                    func_8009061C(&first, (__repair_branch_temp_1 + 0xF) & ~0xF);
                    func_80090358(0);
                    func_8002BDA8(0, 0);
                    D_800DFBD3 = 2;
                }
                break;
            case 1:
            {
                s32 *pCFB74 = &D_800CFB2C;
                D_800DFBD3 = 0;
                *pCFB74 &= ~0x200;
            }
                break;
            }
        } else {
            s32 *pCFB74 = &D_800CFB2C;
            D_800DFBD3 = 0;
            *pCFB74 &= ~0x200;
        }
    } else {
        u8 v = D_800D763F;
        if (v == 0) {
        } else if (v == 1) {
            s32 *pCFB74 = &D_800CFB2C[0];
            s32 val = *pCFB74;
            val &= 0xFFFF7FFF;
            *pCFB74 = val & ~0x200;
        }
    }
    p7670[0x17]++;
}
