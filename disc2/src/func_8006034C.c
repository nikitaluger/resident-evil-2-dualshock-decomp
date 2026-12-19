/* identical to func_80060374 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct S60374 {
    u8 pad00[8];
    u8 unk_08;
    u8 pad09[0x2F];
    s32 unk_38;
    u8 pad3C[4];
    s32 unk_40;
    u8 pad44[0x174];
    void *unk_1B8;
    u8 pad1BC[0x1C];
    s16 unk_1D8;
    s16 unk_1DA;
    u8 pad1DC[0x3C];
    s16 unk_218;
    s16 unk_21A;
    u16 unk_21C;
    s16 unk_21E;
} S60374;

void func_8004A7E0(S60374 *arg0, s32 *arg1, s32 arg2, s32 arg3);
s32 func_8004AA90(s32 arg0, s32 arg1);
void func_800652FC(s16 arg0, s16 arg1, s16 arg2, s16 *arg3);
s32 func_8008D2AC(s32 arg0);
extern s16 D_800A85E0[];
extern s16 D_800A85E2[];
extern s16 D_800A85E4[];
extern s16 D_800A85E6[];
extern s16 D_800A85E8[];
extern s16 D_800A85EA[];
extern s32 D_800CFB90;
extern s32 D_800CFBB0;
extern s32 D_800CFBE8[];
typedef struct { s32 value; } __repair_global_s32;
extern __repair_global_s32 D_800CFBF0;
extern S60374 *D_800CFDD0;

void func_8006034C(S60374 *arg0) {
    s32 pos[3];
    s16 tmp[3];
    s32 flag;

    flag = 0;
    if ((arg0->unk_08 == 0x45) || (arg0->unk_08 == 0x4F)) {
        flag = 1;
    }
    if (!(D_800CFB90 & 0x10000000) || (arg0 != D_800CFDD0)) {
        pos[0] = arg0->unk_1D8;
        pos[2] = arg0->unk_1DA;
        pos[1] = 0;
        func_8004A7E0(arg0, pos, 0, 0);
        return;
    }
    switch (arg0->unk_21C & 3) {
    case 0:
        func_800652FC(*(s16 *)((u8 *)D_800A85E0 + flag * 12), *(s16 *)((u8 *)D_800A85E2 + flag * 12), *(s16 *)((u8 *)D_800A85E4 + flag * 12), tmp);
        arg0->unk_218 = pos[0] = tmp[0];
        pos[1] = tmp[1];
        arg0->unk_21A = pos[2] = tmp[2];
        break;
    case 1:
        {
            s32 t = arg0->unk_218;
            pos[1] = 0;
            pos[0] = t;
            pos[2] = arg0->unk_21A;
        }
        break;
    case 2:
        func_800652FC(*(s16 *)((u8 *)D_800A85E6 + flag * 12), *(s16 *)((u8 *)D_800A85E8 + flag * 12), *(s16 *)((u8 *)D_800A85EA + flag * 12), tmp);
        arg0->unk_218 = pos[0] = tmp[0];
        pos[1] = tmp[1];
        arg0->unk_21A = pos[2] = tmp[2];
        break;
    }
    if (func_8004AA90(pos[0], pos[2]) == 0xFF) {
        s32 *p = D_800CFBE8;
        arg0->unk_218 = (s16)D_800CFBE8[0];
        arg0->unk_21A = (s16)D_800CFBF0.value;
        pos[0] = p[0];
        pos[2] = D_800CFBF0.value;
    }
    func_8004A7E0(arg0, pos, 0, 0);
    arg0->unk_1B8 = &D_800CFBB0;
    arg0->unk_21E = func_8008D2AC(((arg0->unk_38 - arg0->unk_218) * (arg0->unk_38 - arg0->unk_218)) + ((arg0->unk_40 - arg0->unk_21A) * (arg0->unk_40 - arg0->unk_21A)));
}
