/* identical to func_8005F354 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void func_80017054(u8 *pMw, u16 tex_page, u32 mvmu, s16 clut_plus);
void func_800171D0(u8 *pMw, u16 tex_page, u32 mvmu, s16 clut_plus, u8 *pPoly_no);
void func_800172F8(u8 *pMw, u16 tex_page, u32 mvmu, s16 clut_plus, u8 *pPoly_no);
extern u8 D_800117C8[];
extern u8 D_800117E8[];
extern u8 D_800117F8[];
extern u8 D_80011804[];
extern u8 D_8001180C[];

typedef struct {
    u8 pad0[0x104];
    u8 f104;
    u8 f105;
    u8 pad106[8];
    u16 f10E;
    u8 pad110[0x88];
    u8 *f198;
} SArg;

void func_8005F32C(SArg *arg0) {
    u8 buf1[0x20];
    u8 buf2[0xE];
    u8 buf3[0xC];
    u8 buf4[5];
    u8 buf5[0xA];
    u16 flags;
    u8 *w;
    u8 *__repair_phase_w;

    memcpy(buf1, D_800117C8, 0x20);
    memcpy(buf2, D_800117E8, 0xE);
    memcpy(buf3, D_800117F8, 0xC);
    memcpy(buf4, D_80011804, 5);
    memcpy(buf5, D_8001180C, 0xA);
    flags = arg0->f10E;
    if (flags & 0x100) {
        arg0->f10E = flags & 0xFEFF;
        func_80017054(arg0->f198 + 0x814, arg0->f104 + 2, 0, arg0->f105 + 0x1E2);
        func_80017054(arg0->f198 + 0x610, arg0->f104 + 2, 0, arg0->f105 + 0x1E2);
        w = arg0->f198;
        w += 4;
        func_800171D0(w, arg0->f104 + 2, 0, arg0->f105 + 0x1E2, buf1);
        func_800172F8(w, arg0->f104 + 2, 0, arg0->f105 + 0x1E2, buf2);
        __repair_phase_w = arg0->f198;
        __repair_phase_w += 0x564;
        func_800171D0(__repair_phase_w, arg0->f104 + 2, 0xAC0046U, arg0->f105 + 0x1E2, buf3);
        func_800172F8(__repair_phase_w, arg0->f104 + 2, 0xAC0046U, arg0->f105 + 0x1E2, buf4);
        func_800172F8(__repair_phase_w, arg0->f104 + 2, 0xFFDA0004U, arg0->f105 + 0x1E2, buf5);
    }
}
