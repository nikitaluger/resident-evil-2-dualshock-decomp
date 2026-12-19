/* identical to func_8005DDDC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_80077318(s32 arg0, u32 arg1);
s32 func_8008E1AC();
extern u8 D_800CFB90[];
extern u16 D_800D4B3C;

typedef struct {
    char pad0[0x4];
    s8 m4;
    s8 m5;
    char pad6[0x14B];
    s8 m151;
    char pad152[0x4];
    u16 m156;
    char pad158[0xA];
    s16 m162;
    char pad164[0x34];
    void *m198;
    char pad19C[0x1C];
    void *m1B8;
    char pad1BC[0x4];
    s8 m1C0;
    char pad1C1[0x5B];
    s16 m21C;
    char pad21E[0x2];
    s16 m220;
    char pad222[0x1];
    s8 m223;
    s16 m224;
    char pad226[0x4];
    s8 m22A;
} Rec_arg0;

typedef struct {
    char pad0[0xA14];
    s32 mA14;
    char padA18[0x28];
    s32 mA40;
    s32 mA44;
    s32 mA48;
    char padA4C[0x30];
    s16 mA7C;
    s16 mA7E;
    s16 mA80;
    char padA82[0x6];
    s32 mA88;
    char padA8C[0x1C];
    void *mAA8;
    s16 mAAC;
    s16 mAAE;
} Rec_s0;

void func_8005DDB4(void *arg0) {
    void *temp_s0;

    if (*(s32 *)D_800CFB90 & 0x10000000) {
        ((Rec_arg0 *)arg0)->m1B8 = (void *)(D_800CFB90 + 0x20);
        ((Rec_arg0 *)arg0)->m1C0 = 0;
        ((Rec_arg0 *)arg0)->m4 = 1;
        ((Rec_arg0 *)arg0)->m5 = 0;
        ((Rec_arg0 *)arg0)->m162 = 0xC8;
        ((Rec_arg0 *)arg0)->m156 = D_800D4B3C;
    }
    temp_s0 = ((Rec_arg0 *)arg0)->m198;
    ((Rec_arg0 *)arg0)->m21C = 0;
    ((Rec_arg0 *)arg0)->m224 = 0;
    ((Rec_arg0 *)arg0)->m220 = 0;
    ((Rec_arg0 *)arg0)->m223 = 0;
    ((Rec_arg0 *)arg0)->m22A = 0;
    ((Rec_arg0 *)arg0)->m151 = 0;
    ((Rec_s0 *)temp_s0)->mA88 = (s32)(temp_s0 + 0x48);
    ((Rec_s0 *)temp_s0)->mA40 = 8;
    ((Rec_s0 *)temp_s0)->mA14 = 0;
    ((Rec_s0 *)temp_s0)->mAA8 = temp_s0;
    ((Rec_s0 *)temp_s0)->mA44 = -0x1AD;
    ((Rec_s0 *)temp_s0)->mA48 = 0;
    ((Rec_s0 *)temp_s0)->mA7C = 0;
    ((Rec_s0 *)temp_s0)->mA7E = 0;
    ((Rec_s0 *)temp_s0)->mA80 = 0;
    func_8008E1AC(temp_s0 + 0xA7C, temp_s0 + 0xA2C);
    ((Rec_s0 *)temp_s0)->mAAC = 0;
    ((Rec_s0 *)temp_s0)->mAAE = 0;
    ((Rec_s0 *)temp_s0)->mA14 |= 0x40;
    if (func_80077318((s32)(D_800CFB90 + 0x4C7C), 0xFF) != 0) {
        ((Rec_s0 *)temp_s0)->mA14 |= 1;
    }
}
