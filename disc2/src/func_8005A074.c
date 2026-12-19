/* identical to func_8005A09C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void func_800594A0();
s16 func_80085320();
s16 func_80085D88();
s32 func_80012FB8();
s32 func_800132B0();
s32 func_80029C94();
s32 func_80031FB0();
s32 func_800796E0();
s32 func_80084E78();
extern char D_800115A8[];
extern char D_800115C0[];
extern u16 D_80099368;
extern u8 D_8009936A;
extern char D_800A7AD8[];
extern char D_800A7ADC[];
extern char D_800A7ADE[];
extern char D_800A7ADF[];
extern u8 D_800D4203;
extern s8 D_800D4C03[];
extern s32 D_800D52C0;
extern s32 D_800D52CC;
extern s16 D_800D52D4;
extern u8 D_800D52D6;
extern s32 D_800D7564;
extern s32 D_800DBB3C;
extern s32 D_800E2A3C;
extern s32 D_800EADF8;
extern u8 D_801F8E08[];

void func_8005A074(void) {
    s32 temp_s1;
    s32 temp_t0;
    s32 var_s3;
    s32 temp_t1;
    s8 temp_v0;
    s32 temp_s2;

    D_800E2A3C = 1;
    var_s3 = 0;
loop_1:
    func_80031FB0(1);
    func_800796E0(0);
    temp_s2 = D_800D4203;
    temp_s1 = 0x14440;
    temp_s1 = D_800EADF8 + temp_s1;
    if (D_800D4C03[0] != -1) {
        func_80084E78(D_800D4C03[0]);
        D_800D4C03[0] = -1;
    }
    if (temp_s2 != 0xFF) {
        temp_t0 = temp_s2 * 0x10;
        D_800DBB3C = 0x801F8E10;
        D_800D52C0 = *(s32 *)(D_800A7AD8 + temp_t0);
        D_800D52D4 = 0x161;
        D_800D52CC = D_80099368 + (D_8009936A << 0x10) + (*(u16 *)(D_800A7ADC + temp_t0) + (*(D_800A7ADE + temp_t0) << 0x10));
        D_800D52D6 = *(D_800A7ADF + temp_t0);
        D_800D7564 = *(s32 *)(func_80012FB8(0x161, 0x801F8E10, 3, D_800115A8) + 0x801F8E08) + 0x801F8E10;
        do {
            func_80031FB0(1);
        } while ((func_80085D88(0) << 0x10) == 0);
        temp_v0 = func_80085320(D_800D7564, 3, temp_s1);
        D_800D4C03[0] = temp_v0;
        if (temp_v0 == -1) {
            var_s3 += 1;
            func_800594A0(3, 0);
            if (var_s3 == 8) {
                func_80031FB0(1);
                return;
            }
            goto loop_1;
        }
        var_s3 = 0;
        temp_t1 = (temp_s2 * 0x10) | 8;
        D_800D52C0 = *(s32 *)(D_800A7AD8 + temp_t1);
        D_800D52D4 = 0x161;
        D_800D52CC = D_80099368 + (D_8009936A << 0x10) + (*(u16 *)(D_800A7ADC + temp_t1) + (*(D_800A7ADE + temp_t1) << 0x10));
        D_800D52D6 = *(D_800A7ADF + temp_t1);
        if (func_800132B0(0x161, 1, 0x801BFA14, temp_v0, D_800115C0) != -1) {
            func_80029C94();
            func_80031FB0(1);
            D_800E2A3C = 0;
        } else {
            goto loop_1;
        }
    }
}
