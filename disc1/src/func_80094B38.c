extern volatile s32 *D_800B2938;
extern volatile s32 *D_800B2944;
extern volatile s32 *D_800B2964;
extern s32 D_800B2820;
extern s32 D_800B28A4;
extern s32 D_800127F8;
void func_80094C34(s32 *arg0, u32 arg1);
s32 biosA0Printf(s32 *arg0, s32 arg1);

void func_80094B38(s32 arg0) {
    switch (arg0) {
        case 0: {
            s32 *p;
            u32 n;
            *D_800B2964 = 0x80000000;
            *D_800B2938 = 0;
            p = &D_800B2820;
            *D_800B2944 = 0;
            n = 0x20;
            *D_800B2964 = 0x60000000;
            func_80094C34(p, n);
            func_80094C34(&D_800B28A4, 0x20U);
        }
            return;
        case 1: {
            s32 temp;

            *D_800B2964 = 0x80000000;
            *D_800B2938 = 0;
            *D_800B2944 = 0;
            temp = *D_800B2944;
            *D_800B2964 = 0x60000000;
            return;
        }
    }
    biosA0Printf(&D_800127F8, arg0);
}
