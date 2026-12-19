/* identical to func_8002AC94 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    s16 x, y, w, h;
} RECT;

typedef struct {
    u32 tag;
    u32 pad[5];
} DR_MOVE;

typedef struct {
    u32 pad0;
    u32 pad1;
    u32 *pPrim_keep0;
    u32 *pOt;
    DR_MOVE Line_move[2][240];
} LINE_SCR;

extern u8 D_800CE598;
extern LINE_SCR D_800DFD20;

void func_8008FBD4(void *pMove, s16 *rect, s32 a, s32 b);

void func_8002AC94(s32 Line_no, s32 Slide_ofs, s32 Copy_ofs, s32 Draw_ofs) {
    DR_MOVE *pMove;
    RECT Rect;
    u32 D0;
    u32 Id;
    s32 D1;
    LINE_SCR *pLine;

    if (((Slide_ofs | Copy_ofs) != 0) && (Slide_ofs <= 0)) {
        pLine = &D_800DFD20;
        D0 = Line_no + Draw_ofs;
        Id = D_800CE598;
        pMove = &D_800DFD20.Line_move[Id][Line_no];
        Rect.x = -Slide_ofs;
        Rect.w = Slide_ofs + 0x140;
        Rect.h = 1;
        D1 = Line_no + Copy_ofs;
        if (D1 >= 240) {
            Rect.y = Draw_ofs + 239;
        } else if (D1 < 0) {
            Rect.y = Draw_ofs;
        } else {
            Rect.y = D0 + Copy_ofs;
        }
        func_8008FBD4(pMove, (s16 *)&Rect, 0, D0);
        if (Copy_ofs < 0) {
            pMove->tag = (pMove->tag & 0xFF000000) | (*pLine->pOt & 0xFFFFFF);
            *pLine->pOt = (*pLine->pOt & 0xFF000000) | ((u32)pMove & 0xFFFFFF);
            return;
        }
        *pLine->pPrim_keep0 = (*pLine->pPrim_keep0 & 0xFF000000) | ((u32)pMove & 0xFFFFFF);
        pLine->pPrim_keep0 = (u32 *)pMove;
    }
}
