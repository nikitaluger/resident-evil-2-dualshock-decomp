/* identical to func_80078660 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
s32 func_80079144(void);
void func_800788AC(void *arg0, s32 arg1);
void func_8009884C(void *arg0, void *arg1);
extern s32 *D_800AB1D8;
extern s32 *D_800AB1E8;
extern u16 D_800AB1F0;
extern s32 D_800AB1F4;
extern s32 D_800AB1F8;
extern s32 D_800AB1FC;
extern s32 D_800AB200;
extern s32 D_800AB204;
extern s32 D_800AB208;
extern s32 D_800AB20C;
extern volatile s32 D_800AB210;
extern volatile s32 D_800AB214;
extern s32 D_80011DD8;
extern s32 D_80011DE8;
extern u8 D_800AB218[16];
extern s16 D_800D5B40[];
typedef struct { u8 pad00[0x180]; volatile u16 f180; volatile u16 f182; volatile u16 f184; volatile u16 f186; volatile u16 f188; volatile u16 f18A; volatile u16 f18C; volatile u16 f18E; volatile u16 f190; volatile u16 f192; volatile u16 f194; volatile u16 f196; volatile u16 f198; volatile u16 f19A; u8 pad19C[0x1AA - 0x19C]; volatile u16 f1AA; volatile u16 f1AC; volatile u16 f1AE; volatile u16 f1B0; volatile u16 f1B2; volatile u16 f1B4; volatile u16 f1B6; } SBase;
typedef struct { u16 f0; u16 f2; u16 f4; u16 f6; u16 f8; u16 fA; u8 padC[4]; } SRow;
s32 func_80078618(s32 arg0) {
    s32 i; u32 count; s16 *p; SRow *row; s32 rv;
    *D_800AB1E8 |= 0xB0000;
    D_800AB1F4 = 0; D_800AB1F8 = 0; D_800AB1F0 = 0;
    ((SBase *)D_800AB1D8)->f180 = 0;
    ((SBase *)D_800AB1D8)->f182 = 0;
    ((SBase *)D_800AB1D8)->f1AA = 0;
    func_80079144();
    ((SBase *)D_800AB1D8)->f180 = 0;
    ((SBase *)D_800AB1D8)->f182 = 0;
    count = 0;
    while (((SBase *)D_800AB1D8)->f1AE & 0x7FF) {
        count++;
        if (count >= 0xF01) { func_8009884C(&D_80011DD8, &D_80011DE8); break; }
    }
    i = 0; p = D_800D5B40;
    D_800AB1FC = 2; D_800AB200 = 3; D_800AB204 = 8; D_800AB208 = 7;
    ((SBase *)D_800AB1D8)->f1AC = 4;
    ((SBase *)D_800AB1D8)->f184 = 0;
    ((SBase *)D_800AB1D8)->f186 = 0;
    ((SBase *)D_800AB1D8)->f18C = 0xFFFF;
    ((SBase *)D_800AB1D8)->f18E = 0xFFFF;
    ((SBase *)D_800AB1D8)->f198 = 0;
    ((SBase *)D_800AB1D8)->f19A = 0;
    do { *p = 0; i++; p++; } while (i < 0xA);
    rv = 0;
    if (arg0 == 0) {
        ((SBase *)D_800AB1D8)->f190 = 0;
        ((SBase *)D_800AB1D8)->f192 = 0;
        ((SBase *)D_800AB1D8)->f194 = 0;
        ((SBase *)D_800AB1D8)->f196 = 0;
        ((SBase *)D_800AB1D8)->f1B0 = 0;
        ((SBase *)D_800AB1D8)->f1B2 = 0;
        ((SBase *)D_800AB1D8)->f1B4 = 0;
        ((SBase *)D_800AB1D8)->f1B6 = 0;
        D_800AB1F0 = 0x200;
        func_800788AC(D_800AB218, 0x10);
        i = 0; row = (SRow *)D_800AB1D8;
        do { row->f0 = 0; row->f2 = 0; row->f4 = 0x3FFF; row->f6 = 0x200; row->f8 = 0; row->fA = 0; row++; i++; } while (i < 0x18);
        ((SBase *)D_800AB1D8)->f188 = 0xFFFF;
        ((SBase *)D_800AB1D8)->f18A = 0xFF;
        func_80079144(); func_80079144(); func_80079144(); func_80079144();
        ((SBase *)D_800AB1D8)->f18C = 0xFFFF;
        ((SBase *)D_800AB1D8)->f18E = 0xFF;
        func_80079144(); func_80079144(); func_80079144();
        rv = func_80079144();
        rv = 0;
    }
    D_800AB20C = 1;
    ((SBase *)D_800AB1D8)->f1AA = 0xC000;
    D_800AB210 = 0;
    D_800AB214 = 0;
    return rv;
}
