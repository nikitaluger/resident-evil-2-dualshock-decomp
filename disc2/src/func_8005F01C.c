/* identical to func_8005F044 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void func_80017054(u8 *pMw, u16 tex_page, u32 mvmu, s16 clut_plus);
void func_800171D0(u8 *pMw, u16 tex_page, u32 mvmu, s16 clut_plus, u8 *pPoly_no);
void func_800172F8(u8 *pMw, u16 tex_page, u32 mvmu, s16 clut_plus, u8 *pPoly_no);
extern u8 D_8001177C[];
extern u8 D_80011798[];
extern u8 D_800117A0[];
extern u8 D_800117A4[];
extern u8 D_800117AC[];
extern u8 D_800117B8[];

typedef struct {
    u8 pad0[0x104];
    u8 f104;
    u8 f105;
    u8 pad106[8];
    u16 f10E;
    u8 pad110[0x88];
    u8 *f198;
} SArg;

void func_8005F01C(SArg *arg0) {
    u8 buf1[0x1A];
    u8 buf2[6];
    u8 buf3[4];
    u8 buf4[5];
    u8 buf5[9];
    u8 buf6[0xE];
    u16 flags;
    u8 *w;

    memcpy(buf1, D_8001177C, 0x1A);
    memcpy(buf2, D_80011798, 6);
    memcpy(buf3, D_800117A0, 4);
    memcpy(buf4, D_800117A4, 5);
    memcpy(buf5, D_800117AC, 9);
    memcpy(buf6, D_800117B8, 0xE);
    flags = arg0->f10E;
    if (flags & 0x100) {
        arg0->f10E = flags & 0xFEFF;
        func_80017054(arg0->f198 + 0x610, arg0->f104 + 2, 0, arg0->f105 + 0x1E2);
        func_80017054(arg0->f198 + 4, arg0->f104 + 2, 0, arg0->f105 + 0x1E2);
        w = arg0->f198 + 0x564;
        func_800171D0(w, arg0->f104 + 2, 0x850000U, arg0->f105 + 0x1E2, buf1);
        func_800172F8(w, arg0->f104 + 2, 0x850000U, arg0->f105 + 0x1E2, buf2);
        func_800171D0(w, arg0->f104 + 2, 0x50U, arg0->f105 + 0x1E2, buf3);
        func_800172F8(w, arg0->f104 + 2, 0x50U, arg0->f105 + 0x1E2, buf4);
        func_800171D0(w, arg0->f104 + 2, 0x380044U, arg0->f105 + 0x1E2, buf5);
        func_800172F8(w, arg0->f104 + 2, 0x380044U, arg0->f105 + 0x1E2, buf6);
        func_80017054(arg0->f198 + 0x814, arg0->f104 + 2, 0, arg0->f105 + 0x1E2);
    }
}
