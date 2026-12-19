typedef struct {
    unsigned char field0;
    unsigned char pad1;
    short field2;
    short field4;
    short field6;
    short field8;
} SLOT;

extern SLOT *D_800A2690;
extern unsigned char D_800EAC28[];

SLOT *func_800397B8(unsigned char *);
int func_800397E4(unsigned char *);

void padVibFadeSet(int arg0, int arg1, int arg2, int arg3) {
    SLOT *temp_v0;

    if ((func_800397E4(D_800EAC28) < 0x20U) && (arg0 != 0)) {
        temp_v0 = func_800397B8(D_800EAC28);
        D_800A2690 = temp_v0;
        temp_v0->field0 = 1;
        D_800A2690->field4 = arg0;
        D_800A2690->field2 = arg3;
        D_800A2690->field8 = (short) (arg1 << 7);
        D_800A2690->field6 = (short) (((arg2 - arg1) << 7) / arg0);
    }
}
