s32 rotAverageNclip3(void *v0, void *v1, void *v2, void *sxy0, void *sxy1, void *sxy2, s32 *ir0, s32 *otz, s32 *flag);
s32 storeProjectedDepths(void *sz0, void *sz1, void *sz2);
s32 func_8008EE84(s32 packet, void *work, s32 depth, void *state);

/* Packed on purpose: the ROM copies these unaligned (lwl/lwr/swl/swr). */
typedef struct { s32 w0; s32 w1; } __attribute__((packed)) SdPair32;
typedef struct { s32 w0; } __attribute__((packed)) SdWord32;

typedef struct SubdivVert {
    /* 0x00 */ SdPair32 pos;  /* vertex (x, y, z, pad) */
    /* 0x08 */ s32 inSxy;     /* screen XY from the source packet */
    /* 0x0C */ s32 color;     /* colour/code word from the source packet */
    /* 0x10 */ s32 outSxy;    /* screen XY re-projected by rotAverageNclip3 */
    /* 0x14 */ s32 sz;        /* projected depth (SZ) */
} SubdivVert;                /* 0x18 bytes */

typedef struct SubdivWork {
    /* 0x00 */ u8 pad00[0xC];
    /* 0x0C */ u16 inY0;       /* Y of the first source screen XY */
    /* 0x0E */ u16 inY1;       /* Y of the second */
    /* 0x10 */ SdWord32 color; /* colour/code word copied from the source packet */
    /* 0x14 */ s32 ot;         /* ordering-table entry for the primitive */
    /* 0x18 */ SubdivVert v[3];
    /* 0x60 */ u8 subdivState[0x48]; /* scratch used by func_8008EE84 */
    /* 0xA8 */ SubdivVert *v0;
    /* 0xAC */ SubdivVert *v1;
    /* 0xB0 */ SubdivVert *v2;
} SubdivWork;

/**
 * DivideGT3: re-projects the three vertices of one door triangle and, when it
 * is still visible, records their screen coordinates, colours and depths in
 * the subdivision work area, then asks func_8008EE84 to split the triangle
 * into smaller primitives. Returns the updated primitive packet cursor.
 */
s32 DivideGT3(SdPair32 *v0, SdPair32 *v1, SdPair32 *v2, s32 *xy0, s32 *xy1, s32 *xy2, s32 *color0, s32 *color1, s32 *color2, s32 packet, s32 ot, SubdivWork *work) {
    s32 sp28;
    s32 sp2C;
    s32 sp30;
    void *subdivState;
    s32 curPacket;

    curPacket = packet;
    work->v0 = &work->v[0];
    work->v1 = &work->v[1];
    work->v2 = &work->v[2];
    work->v[0].pos = *v0;
    work->v[1].pos = *v1;
    work->v[2].pos = *v2;
    subdivState = work->subdivState;
    if (rotAverageNclip3(&work->v[0].pos, &work->v[1].pos, &work->v[2].pos, &work->v[0].outSxy, &work->v[1].outSxy, &work->v[2].outSxy, &sp28, &sp2C, &sp30) > 0) {
        storeProjectedDepths(&work->v[0].sz, &work->v[1].sz, &work->v[2].sz);
        work->ot = ot;
        work->color = *(SdWord32 *)color0;
        work->inY0 = *(u16 *)((u8 *)xy0 + 2);
        work->inY1 = *(u16 *)((u8 *)xy1 + 2);
        work->v[0].inSxy = *xy0;
        work->v[1].inSxy = *xy1;
        work->v[2].inSxy = *xy2;
        work->v[0].color = *color0;
        work->v[1].color = *color1;
        work->v[2].color = *color2;
        curPacket = func_8008EE84(curPacket, work, 0, subdivState);
    }
    return curPacket;
}
