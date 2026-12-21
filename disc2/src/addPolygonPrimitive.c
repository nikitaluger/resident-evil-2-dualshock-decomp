s32 func_8008EDA4(void *arg0, void *arg1, void *arg2, void *arg3, void *arg4, void *arg5, s32 *arg6, s32 *arg7, s32 *arg8);
s32 func_8008ED84(void *arg0, void *arg1, void *arg2);
s32 func_8008EE3C(s32 arg0, void *arg1, s32 arg2, void *arg3);

typedef struct { s32 x; s32 y; } __attribute__((packed)) Vec2i;
typedef struct { s32 value; } __attribute__((packed)) PackedWord;

/* Per-primitive work area embedded in the render environment.  It holds three
 * vertices, each with its source vector, packed texture coordinate, colour,
 * projected screen coordinate and depth, plus the ordering-table entry. */
typedef struct PolyWork {
    u8 pad_0[0xC];
    u16 attr0;          /* 0x0C: attribute half of tex0 */
    u16 attr1;          /* 0x0E: attribute half of tex1 */
    PackedWord color;   /* 0x10: base colour */
    s32 otEntry;        /* 0x14: ordering-table entry */
    Vec2i v0;           /* 0x18: source vector 0 */
    s32 tex0;           /* 0x20: packed texture coordinate 0 */
    s32 color0;         /* 0x24 */
    s32 sxy0;           /* 0x28: projected screen coordinate 0 */
    s32 sz0;            /* 0x2C: depth 0 */
    Vec2i v1;           /* 0x30: source vector 1 */
    s32 tex1;           /* 0x38 */
    s32 color1;         /* 0x3C */
    s32 sxy1;           /* 0x40 */
    s32 sz1;            /* 0x44 */
    Vec2i v2;           /* 0x48: source vector 2 */
    s32 tex2;           /* 0x50 */
    s32 color2;         /* 0x54 */
    s32 sxy2;           /* 0x58 */
    s32 sz2;            /* 0x5C */
    s32 dest;           /* 0x60: primitive destination */
    u8 pad_64[0x44];
    Vec2i *pV0;         /* 0xA8: point at v0 */
    Vec2i *pV1;         /* 0xAC: point at v1 */
    Vec2i *pV2;         /* 0xB0: point at v2 */
} PolyWork;

/**
 * Prepares one three-vertex polygon primitive and threads it into the render
 * list.  It copies the three source vectors into the work area, projects them
 * (screen coordinates and depth) and, when the triangle survives the projection
 * test, fills the texture coordinates, colours and ordering-table entry before
 * handing the work to func_8008EE3C.  Returns the updated list head.
 */
s32 addPolygonPrimitive(Vec2i *vec0, Vec2i *vec1, Vec2i *vec2, void *src0, void *src1, s32 *tex2, s32 *pColor0, s32 *pColor1, s32 *pColor2, s32 listHead, s32 otEntry, PolyWork *work) {
    s32 out0;
    s32 out1;
    s32 out2;
    void *dest;
    s32 result;

    result = listHead;
    work->pV0 = &work->v0;
    work->pV1 = &work->v1;
    work->pV2 = &work->v2;
    work->v0 = *vec0;
    work->v1 = *vec1;
    work->v2 = *vec2;
    dest = &work->dest;
    if (func_8008EDA4(&work->v0, &work->v1, &work->v2, &work->sxy0, &work->sxy1, &work->sxy2, &out0, &out1, &out2) > 0) {
        func_8008ED84(&work->sz0, &work->sz1, &work->sz2);
        work->otEntry = otEntry;
        work->color = *(PackedWord *)pColor0;
        work->attr0 = *(u16 *)((u8 *)src0 + 2);
        work->attr1 = *(u16 *)((u8 *)src1 + 2);
        work->tex0 = *(s32 *)src0;
        work->tex1 = *(s32 *)src1;
        work->tex2 = *tex2;
        work->color0 = *(s32 *)pColor0;
        work->color1 = *pColor1;
        work->color2 = *pColor2;
        result = func_8008EE3C(result, work, 0, dest);
    }
    return result;
}
