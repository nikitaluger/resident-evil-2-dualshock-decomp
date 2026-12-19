/* identical to func_80034A84 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void func_80084E78(s16 arg0);
s16 func_80085320(s32 arg0, s16 arg1, s32 arg2);
s16 func_80085A24(s32 arg0, s16 arg1);
s16 func_80085D88(s16 arg0);
extern s8 D_800D4C00[];
extern s32 D_800D7558;
extern s32 D_800DBB30;
extern s32 D_801FC330;

typedef struct Rec { s32 w[4]; } Rec;
typedef struct Rec8 { u8 b[8]; } Rec8;

void func_80034AA0(void) {
    s8 temp_v0;
    s8 *p;
    Rec *var_a2;
    Rec *end;
    Rec *var_a3;

    var_a3 = (Rec *)0x801FB700;
    var_a2 = (Rec *)0x80192A20;
    do {
        end = (Rec *)0x80193650;
    } while (0);
    do {
        *var_a3 = *var_a2;
        var_a2++;
        var_a3++;
    } while (var_a2 != end);
    *(Rec8 *)var_a3 = *(Rec8 *)var_a2;
    p = D_800D4C00;
    D_800D7558 = D_801FC330 + 0x801FB700;
    if (*p >= 0) {
        func_80084E78(*p);
        *p = -1;
    }
    D_800DBB30 = 0x801FB700;
    do {
        temp_v0 = func_80085320(D_800D7558, 0, 0x3DC50);
        D_800D4C00[0] = temp_v0;
    } while (temp_v0 == -1);
    func_80085A24(0x80193658, D_800D4C00[0]);
    func_80085D88(1);
}
