/* identical to func_80073AB0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_8008F7E0(s32 arg0, s32 arg1);
void func_8008F8D0(s32 *arg0, s32 *arg1);
extern u8 D_800CE598[];
extern s32 D_800CFB90;
extern u8 D_800D5BB8;
extern s16 D_800D5BE4;
extern s16 D_800D5BE6;
extern s16 D_800D5BE8;
extern s16 D_800D5BEA;
typedef struct Prim { u8 pad0[8]; s16 x; s16 y; u8 pad12[2]; s16 f14; u8 pad16[24]; } Prim;
typedef struct XY { u16 x; u16 y; } XY;
extern XY D_800AAEB8[];
extern XY D_800AAEEC[];
extern char D_800D6A40[];
extern char D_800D6B48[];
void func_80073A68(void) {
    s32 sp10;
    s32 sp18;
    s32 *temp_s5;
    Prim *p1;
    Prim *p2;
    s32 temp_fp;
    s32 temp_s7;
    u32 i;
    u32 n;
    u32 m;
    p1 = (Prim *)0x80198700;
    p2 = (Prim *)0x80198A00;
    n = 0xD;
    m = 0xA;
    temp_s5 = (D_800CE598[0] << 5) + (&D_800CE598[0] - 0x23E0);
    temp_fp = D_800D5BE4 - 0x33;
    temp_s7 = D_800D5BE6 - 0xD;
    sp10 = D_800D5BE8 + temp_fp;
    sp18 = D_800D5BEA + temp_s7 + 6;
    if (D_800CE598[0] != 0) { p1 = (Prim *)0x80198714; }
    do {
        n -= 1;
        p1->x = (s16)(D_800AAEB8[n].x + temp_fp);
        p1->y = (s16)(D_800AAEB8[n].y + temp_s7);
        func_8008F8D0(temp_s5, (s32 *)p1);
        p1++;
    } while (n >= 4);
    if (D_800D5BB8 == 0) {
        if (D_800CFB90 & 0x10000000) {
            i = m;
            do {
                i -= 1; m -= 1;
                p2->x = (s16)(D_800AAEEC[i].x + sp10);
                p2->y = (s16)(D_800AAEEC[i].y + sp18);
                func_8008F8D0(temp_s5, (s32 *)p2);
                p2++;
            } while (m >= 3);
        }
    }
    func_8008F8D0(temp_s5, (D_800CE598[0] * 0xC) + D_800D6A40);
    do {
        n -= 1;
        p1->x = (s16)(D_800AAEB8[n].x + temp_fp);
        p1->y = (s16)(D_800AAEB8[n].y + temp_s7);
        p1->f14 = func_8008F7E0(0, 0x1E6);
        func_8008F8D0(temp_s5, (s32 *)p1);
        p1++;
    } while (n != 0);
    if ((D_800D5BB8 == 0) && (D_800CFB90 & 0x10000000)) {
        i = m;
        do {
            i -= 1;
            p2->x = (s16)(D_800AAEEC[i].x + sp10);
            p2->y = (s16)(D_800AAEEC[i].y + sp18);
            p2->f14 = func_8008F7E0(0, 0x1E6);
            func_8008F8D0(temp_s5, (s32 *)p2);
            p2++;
        } while (i != 0);
    }
    func_8008F8D0(temp_s5, (D_800CE598[0] * 0xC) + D_800D6B48);
}
