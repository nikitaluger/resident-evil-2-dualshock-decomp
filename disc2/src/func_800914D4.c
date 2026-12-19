/* identical to func_8009151C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_80091764(s32 arg0, s32 arg1, s32 arg2);
typedef struct S913_In {
    s16 f00;
    s16 f02;
    u16 f04;
    u16 f06;
    s16 f08;
    s16 f0A;
    u8 pad0C[8];
    u16 f14;
    u8 f16;
    u8 f17;
    u8 f18;
    u8 f19;
    u8 f1A;
    u8 f1B;
} S913_In;
typedef struct S913_Rc {
    u16 x;
    u16 y;
    u16 w;
    u16 h;
} S913_Rc;
s32 func_800917BC(s16 arg0, s16 arg1);
s32 func_80091888(s16 arg0, s16 arg1);
s32 func_80091954(s32 arg0, s32 arg1);
s32 func_80091998(u8 *arg0);
extern s16 D_800B26C0;
extern s16 D_800B26C2;

void func_800914D4(void *arg0, S913_In *arg1) {
    S913_Rc rc;
    S913_In *pIn;
    s32 *pOut;
    s32 i;
    u16 temp_v0;
    s16 var_v0_2;
    s32 bg1;
    s32 bg2;

    pIn = arg1;
    pOut = (s32 *)arg0;
    pOut[1] = func_800917BC(pIn->f00, pIn->f02);
    pOut[2] = func_80091888((s16) ((pIn->f04 + (u16) pIn->f00) - 1), (s16) (((u16) pIn->f02 + pIn->f06) - 1));
    pOut[3] = func_80091954(pIn->f08, pIn->f0A);
    pOut[4] = func_80091764(pIn->f17, pIn->f16, pIn->f14);
    pOut[5] = func_80091998((u8 *)pIn + 0xC);
    pOut[6] = 0xE6000000;
    i = 7;
    if (pIn->f18 != 0)
    {
        rc.x = (u16) pIn->f00;
        rc.y = (u16) pIn->f02;
        rc.w = pIn->f04;
        rc.h = pIn->f06;
        if ((s16) rc.w >= 0)
        {
            if ((D_800B26C0 - 1) >= (s16) rc.w)
            {
                temp_v0 = rc.w;
            }
            else
            {
                temp_v0 = D_800B26C0 - 1;
            }
        }
        else
        {
          temp_v0 = 0;
        }
        rc.w = temp_v0;
        if ((s16) rc.h >= 0)
        {
            if ((D_800B26C2 - 1) >= (s16) rc.h)
            {
                var_v0_2 = rc.h;
            }
            else
            {
                var_v0_2 = D_800B26C2 - 1;
            }
        }
        else
        {
            var_v0_2 = 0;
        }
        rc.h = var_v0_2;
        if ((rc.x & 0x3F) || (rc.w & 0x3F))
        {

            rc.x = rc.x - (u16) pIn->f08;
            rc.y = rc.y - (u16) pIn->f0A;
            pOut[i++] = (pIn->f1B << 0x10) | (bg2 = (pIn->f1A << 8) | 0x60000000) | pIn->f19;
            pOut[i++] = *(s32 *) &rc.x;
            pOut[i++] = *(s32 *) &rc.w;
            rc.x = rc.x + (u16) pIn->f08;
            rc.y = rc.y + (u16) pIn->f0A;
        }
        else
        {

            pOut[i++] = 0x02000000 | (pIn->f1B << 0x10) | (pIn->f1A << 8) | pIn->f19;
            pOut[i++] = *(s32 *) &rc.x;
            pOut[i++] = *(s32 *) &rc.w;
        }
    }
    *(u8 *)((s8 *)pOut + 3) = i - 1;
}
