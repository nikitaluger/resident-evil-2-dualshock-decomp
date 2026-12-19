void SsVabClose(s16 arg0);
s16 SsVabOpenHeadSticky(s32 arg0, s16 arg1, s32 arg2);
s16 SsVabTransBody(s32 arg0, s16 arg1);
s16 SsVabTransCompleted(s16 arg0);
extern s8 Vab_id[];
extern s32 pVh_tbl;
extern s32 pEdt_adr;
extern s32 D_801FC330;

typedef struct Rec { s32 w[4]; } Rec;
typedef struct Rec8 { u8 b[8]; } Rec8;

void func_80034A84(void) {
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
    p = Vab_id;
    pVh_tbl = D_801FC330 + 0x801FB700;
    if (*p >= 0) {
        SsVabClose(*p);
        *p = -1;
    }
    pEdt_adr = 0x801FB700;
    do {
        temp_v0 = SsVabOpenHeadSticky(pVh_tbl, 0, 0x3DC50);
        Vab_id[0] = temp_v0;
    } while (temp_v0 == -1);
    SsVabTransBody(0x80193658, Vab_id[0]);
    SsVabTransCompleted(1);
}
