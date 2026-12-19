/* identical to func_800600B8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void func_800171D0(u8 *pMw, u16 tex_page, u32 mvmu, s16 clut_plus, u8 *pPoly_no);
void func_800172F8(u8 *pMw, u16 tex_page, u32 mvmu, s16 clut_plus, u8 *pPoly_no);
extern u8 D_80011924[];
extern u8 D_80011948[];
extern u8 D_800118FC[];
extern u8 D_80011918[];

typedef struct {
    u8 pad0[0x104];
    u8 f104;
    u8 f105;
    u8 pad106[8];
    u16 f10E;
    u8 pad110[0x88];
    u8 *f198;
} SArg;

void func_80060090(SArg *arg0) {
    u8 buf1[0x22];
    u8 buf2[0x11];
    u8 buf3[0x19];
    u8 buf4[0xA];
    u16 flags;
    u8 *w;

    memcpy(buf1, D_80011924, 0x22);
    memcpy(buf2, D_80011948, 0x11);
    memcpy(buf3, D_800118FC, 0x19);
    memcpy(buf4, D_80011918, 0xA);
    flags = arg0->f10E;
    if (flags & 0x200) {
        arg0->f10E = flags & 0xFDFF;
        w = arg0->f198;
        w += 4;
        func_800171D0(w, arg0->f104 + 2, 0x800000, arg0->f105 + 0x1E2, buf1);
        func_800172F8(w, arg0->f104 + 2, 0x800000, arg0->f105 + 0x1E2, buf2);
        w = arg0->f198;
        w += 0x564;
        func_800171D0(w, arg0->f104 + 2, 0x34004E, arg0->f105 + 0x1E2, buf3);
        func_800172F8(w, arg0->f104 + 2, 0x34004E, arg0->f105 + 0x1E2, buf4);
    }
}
