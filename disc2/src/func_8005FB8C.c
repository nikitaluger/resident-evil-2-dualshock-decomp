/* identical to func_8005FBB4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void func_80017054(u8 *pMw, u16 tex_page, u32 mvmu, s16 clut_plus);
void func_800171D0(u8 *pMw, u16 tex_page, u32 mvmu, s16 clut_plus, u8 *pPoly_no);
void func_800172F8(u8 *pMw, u16 tex_page, u32 mvmu, s16 clut_plus, u8 *pPoly_no);
extern u8 D_80011738[];
extern u8 D_8001175C[];
extern u8 D_800118D0[];
extern u8 D_80011774[];

typedef struct {
    u8 pad0[0x104];
    u8 f104;
    u8 f105;
    u8 pad106[8];
    u16 f10E;
    u8 pad110[0x88];
    u8 *f198;
} SArg;

void func_8005FB8C(SArg *arg0) {
    u8 buf1[0x21];
    u8 buf2[0xC];
    u8 buf3[0xE];
    u8 buf4[5];
    u8 *w;

    memcpy(buf1, D_80011738, 0x21);
    memcpy(buf2, D_8001175C, 0xC);
    memcpy(buf3, D_800118D0, 0xE);
    memcpy(buf4, D_80011774, 5);
    func_80017054(arg0->f198 + 4, arg0->f104 + 2, 0, arg0->f105 + 0x1E2);
    w = arg0->f198;
    w += 0x564;
    func_800171D0(w, arg0->f104 + 2, 0xC0FFFA, arg0->f105 + 0x1E2, buf1);
    func_800172F8(w, arg0->f104 + 2, 0xC0FFFA, arg0->f105 + 0x1E2, buf2);
    func_800171D0(w, arg0->f104 + 2, 0x2F0000, arg0->f105 + 0x1E2, buf3);
    func_800172F8(w, arg0->f104 + 2, 0x2F0000, arg0->f105 + 0x1E2, buf4);
    func_80017054(arg0->f198 + 0x610, arg0->f104 + 2, 0, arg0->f105 + 0x1E2);
    func_80017054(arg0->f198 + 0x6BC, arg0->f104 + 2, 0, arg0->f105 + 0x1E2);
    func_80017054(arg0->f198 + 0x814, arg0->f104 + 2, 0, arg0->f105 + 0x1E2);
    func_80017054(arg0->f198 + 0x8C0, arg0->f104 + 2, 0, arg0->f105 + 0x1E2);
}
