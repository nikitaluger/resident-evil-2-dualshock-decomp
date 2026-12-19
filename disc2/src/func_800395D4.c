/* identical to func_800395B8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char field0;
    unsigned char pad1;
    short field2;
    short field4;
    short field6;
    short field8;
} SLOT;

extern SLOT *D_800A264C;
extern unsigned char D_800EABE0[];

SLOT *func_800397D4(unsigned char *);
int func_80039800(unsigned char *);

void func_800395D4(int arg0, int arg1, int arg2, int arg3) {
    SLOT *temp_v0;

    if ((func_80039800(D_800EABE0) < 0x20U) && (arg0 != 0)) {
        temp_v0 = func_800397D4(D_800EABE0);
        D_800A264C = temp_v0;
        temp_v0->field0 = 1;
        D_800A264C->field4 = arg0;
        D_800A264C->field2 = arg3;
        D_800A264C->field8 = (short) (arg1 << 7);
        D_800A264C->field6 = (short) (((arg2 - arg1) << 7) / arg0);
    }
}
