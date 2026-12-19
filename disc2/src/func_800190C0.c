/* identical to func_800190C0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_80085E58(s32 arg0);
typedef struct Blk32 {
    s32 w[8];
} Blk32;
typedef struct S190_Top {
    u8 pad[0x24];
    s32 f24;
} S190_Top;
s32 func_8008E1AC();
s32 func_8002CEB0();
s32 func_80085E58();
void func_800197F4(void *arg0, void *arg1, u8 *arg2);
s32 func_80019B3C();
void func_8002E7A4(void *arg0);
s32 func_8002EA5C(s32 arg0, u8 arg1, void *arg2);
extern char D_8009A8A4[];
extern char D_8009A938[];
extern char D_8009A9CC[];
extern char D_8009AA94[];
extern char D_8009AB14[];
extern S190_Top *D_800CE2DC;
extern u8 D_800CFB35;
extern s32 D_800CFB90;
extern s16 D_800D47D8;
extern Blk32 D_800DCB60;
extern Blk32 D_800E2A48;

void func_800190C0(void *arg0) {
    Blk32 Save_ws;
    s8 *m2;
    s8 *m2_00;
    s8 *pP_ptr;

    pP_ptr = *(s8 **)((s8 *)arg0 + 0x198);
    func_8008E1AC((u8 *)arg0 + 0x74, (u8 *)arg0 + 0x24);
    m2_00 = pP_ptr + 0x48;
    func_8002CEB0((u8 *)arg0 + 0x24, pP_ptr + 0x18, m2_00);
    m2 = pP_ptr + 0xAC + 0x48;
    func_8002CEB0(m2_00, pP_ptr + 0xAC + 0x18, m2);
    func_8002CEB0(m2, pP_ptr + 0x158 + 0x18, pP_ptr + 0x158 + 0x48);
    func_8002CEB0(m2, pP_ptr + 0x374, pP_ptr + 0x3A4);
    func_8002CEB0(m2_00, pP_ptr + 0x624, pP_ptr + 0x654);
    func_8002CEB0(m2_00, pP_ptr + 0x828, pP_ptr + 0x858);
    func_80085E58(1);
    func_800197F4(arg0, pP_ptr, (u8 *)D_8009A8A4);
    func_800197F4(arg0, pP_ptr, (u8 *)D_8009A938);
    func_800197F4(arg0, pP_ptr, (u8 *)D_8009A9CC);
    func_800197F4(arg0, pP_ptr, (u8 *)D_8009AA94);
    func_800197F4(arg0, pP_ptr, (u8 *)D_8009AB14);
    func_80085E58(1);
    func_80019B3C(arg0);
    if ((D_800CFB90 & 0x10000) && (D_800CFB35 == 2 || func_8002EA5C(D_800CE2DC->f24 + (D_800D47D8 << 5), D_800CFB35, (u8 *)arg0 + 0x38) != 0)) {
        s8 *pTmp;
        func_8002E7A4(arg0);
        pTmp = *(s8 **)((s8 *)arg0 + 0x198);
        *(s8 **)((s8 *)arg0 + 0x198) = *(s8 **)((s8 *)arg0 + 0x1A4);
        func_800197F4(arg0, pP_ptr, (u8 *)D_8009A8A4);
        func_800197F4(arg0, pP_ptr, (u8 *)D_8009A938);
        func_800197F4(arg0, pP_ptr, (u8 *)D_8009A9CC);
        func_800197F4(arg0, pP_ptr, (u8 *)D_8009AA94);
        func_800197F4(arg0, pP_ptr, (u8 *)D_8009AB14);
        Save_ws = D_800DCB60;
        D_800DCB60 = D_800E2A48;
        func_80019B3C(arg0);
        D_800DCB60 = Save_ws;
        *(s8 **)((s8 *)arg0 + 0x198) = pTmp;
    }
}
