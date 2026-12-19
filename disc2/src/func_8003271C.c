/* identical to func_80032700 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
s32 func_80085E58(s32 arg0);
extern u8 D_800CE598;
extern unsigned short D_800D7640;
extern signed short D_800DFAA2;
extern signed int D_800CE2B4;
extern signed int D_800CFB2C;
extern unsigned char D_800D41F2;
extern signed char D_800DFD13;
extern char D_800DFA98[];
extern char D_800D7628[];
extern char D_800D7590[];

typedef struct {
    unsigned char pad00[0x10];
    unsigned char f10;
    unsigned char pad11[3];
    unsigned char f14;
    unsigned char f15;
    unsigned char f16;
    unsigned char pad17;
    unsigned short f18;
    unsigned char pad1A[6];
    unsigned short f20;
} SP;

typedef struct {
    unsigned char pad00[0x5A];
    unsigned short f5A;
    unsigned short f5C;
} SQ;

typedef struct {
    signed int f0;
    signed int f4;
} SPkt;

void func_80090358(signed int arg0);
signed int func_80085E58(signed int arg0);
void *func_800909CC(void *arg0);
signed int func_80090C24(void *arg0);
void func_800904EC(void *arg0, signed int arg1, signed int arg2, signed int arg3);
void func_80033338(void);
signed int func_80032FE8(void);
void func_80038BD8(signed int arg0);
void func_800329A0(void);

void func_8003271C(void) {
    SPkt pkt;
    signed int temp_a0;
    signed int temp_v1;
    signed int var_v0;
    signed int var_v0_3;
    unsigned char *p1;
    char *p;
    SQ *q;
    signed int mask;

    func_80090358(0);
    func_80085E58(2);
    p1 = &D_800CE598;
    p = D_800DFA98;
    func_800909CC((void *)(((*p1) * 0x98) + p));
    p += 0x5C;
    func_80090C24((void *)(((*p1) * 0x98) + p));
    p = D_800D7628;
    q = (SQ *)D_800D7590;
    if (D_800D7640 < 2U) {
        mask = 0xF00000;
        if (D_800DFAA2 == 0) {
            var_v0 = (*p1) != 0;
        } else {
            var_v0 = (*p1) == 0;
        }
        pkt.f0 = -var_v0 & mask;
        if (q->f5C == 1) {
            pkt.f4 = 0xF001E0;
        } else {
            pkt.f4 = 0xF00140;
        }
        func_800904EC(&pkt, 0, 0, 0);
        if (((SP *)p)->f18 == 0) {
            *(volatile signed int *)&D_800CFB2C |= 0x8000;
            if (D_800D41F2 != 0x11) {
                func_80033338();
            }
        }
    }
    ((SP *)p)->f18++;
    temp_a0 = func_80032FE8();
    if ((((unsigned char *)p)[0x15] == 0) && (((unsigned char *)p)[0x14] == 0)) {
        var_v0_3 = 0;
        do {
        } while (var_v0_3 == 0);
    }
    var_v0_3 = temp_a0 << 16;
    temp_v1 = var_v0_3 >> 16;
    if (temp_v1 != 0) {
        if (temp_v1 == 1) {
            ((SP *)p)->f16 = 1;
            D_800DFD13 = 0;
        } else {
            signed int f5a;
            f5a = q->f5A;
            ((SP *)p)->f16 = 2;
            D_800DFD13 = 2;
            q->f5A = (unsigned short)((f5a & 0xFF7F) | 0x40);
        }
    } else if ((((q->f5A & 2) || ((unsigned short)((SP *)p)->f18 >= 0x3DU)) && (((SP *)p)->f20 != 0))) {
        func_80038BD8(temp_a0);
        if (D_800CE2B4 & 0x800) {
            signed int f5a;
            f5a = q->f5A;
            ((SP *)p)->f16 = 2;
            D_800DFD13 = 2;
            q->f5A = (unsigned short)((f5a & 0xFF7F) | 0x40);
        }
    }
    if ((((SP *)p)->f16 != 0) && (((SP *)p)->f18 & 1)) {
        ((SP *)p)->f18 = 0;
        ((SP *)p)->f10++;
        func_800329A0();
    }
}
