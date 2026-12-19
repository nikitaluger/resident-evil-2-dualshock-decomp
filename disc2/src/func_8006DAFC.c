/* identical to func_8006DB44 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    u32 tag;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    u8 u0, v0;
    u16 clut;
    s16 w, h;
} SPRT;

extern u8 D_800A9AC0[];
extern char D_800D6B78[];

u16 func_8008F7E0(s32 a, s32 b);
void func_80091264(void *a, s32 b, s32 c, s32 d, s32 e);

void func_8006DAFC(void) {
    SPRT *sp;
    u8 *pMapTbl;
    s32 tbl_ofs;
    s32 col_cnt;
    u8 map_bits;
    s16 sz;
    u8 ccode;
    u8 grey;
    u8 tex_v;

    sp = (SPRT *)0x8019C000;
    ccode = 0x64;
    grey = 0x80;
    tex_v = 0xF8;
    pMapTbl = (u8 *)(D_800A9AC0 + 0x8A);
    tbl_ofs = 112;
    do {
        pMapTbl -= 8;
        tbl_ofs -= 8;
        col_cnt = 2;
        do {
            *(u8 *)((u8 *)sp + 3) = 4;
            sp->code = ccode;
            sp->r0 = grey;
            sp->g0 = grey;
            sp->b0 = grey;
            if (D_800A9AC0[tbl_ofs + 0x1B] != 0) {
                do { map_bits = *pMapTbl; } while (0);
                do { sp->v0 = tex_v; } while (0);
                sp->u0 = (map_bits & 3) << 3;
            } else {
                map_bits = *pMapTbl;
                sp->v0 = tex_v;
                sp->u0 = (map_bits & 3) * 8 + 0x20;
            }
            sp->x0 = *(u16 *)(D_800A9AC0 + tbl_ofs + 0x1C);
            sp->y0 = *(u16 *)(D_800A9AC0 + tbl_ofs + 0x1E);
            sz = 8;
            sp->w = sz;
            sp->h = sz;
            sz = 0;
            sp->clut = func_8008F7E0(256, 508);
            sp++;
            col_cnt--;
        } while (col_cnt != 0);
    } while (pMapTbl != (u8 *)(D_800A9AC0 + 0x1A));
    func_80091264(D_800D6B78, 0, 0, 0x17, 0);
    func_80091264(D_800D6B78 + 0xC, 0, 0, 0x17, 0);
}
