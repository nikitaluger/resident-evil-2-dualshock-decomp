typedef struct { s32 w[8]; } EspMat894;
typedef struct { u16 x; u16 y; u16 z; } EspVec6_894;
typedef struct { u16 x; u16 y; u16 z; u16 pad; } EspVec8_894;
typedef struct {
    u8 pad00[0x18];
    u16 Be_flg;
    u8 pad1A[6];
    u8 pad20[2];
    s16 f22;
    EspVec8_894 Mov;
    EspVec8_894 Vec2C;
    EspVec6_894 Pos;
    u8 pad3A[2];
    EspVec6_894 PrevPos;
    u8 pad42[10];
    EspMat894 Rot;
    EspMat894 *pRotSrc;
} EspWork894;

extern EspWork894 *gEspCurrent;
extern s32 gIdentityMatrix[];
void RotMatrixY(s32 arg0, void *arg1);

/**
 * Updates the current ESP work position from its movement/offset vectors using GTE rotation.
 * Uses a source rotation matrix when flagged, otherwise builds a Y-rotation matrix from the work angle.
 */
void espUpdatePosition(void) {
    s32 *scratch;
    s32 *outVec;
    if ((gEspCurrent->Be_flg & 0x800) != 0) {
        gEspCurrent->Rot = *gEspCurrent->pRotSrc;
    }
    *(EspMat894 *)0x1F800000 = *(EspMat894 *)gIdentityMatrix;
    *(s32 *)&gEspCurrent->PrevPos = *(s32 *)&gEspCurrent->Pos;
    gEspCurrent->PrevPos.z = gEspCurrent->Pos.z;
    if ((gEspCurrent->Be_flg & 0x400) != 0) {
        gte_SetRotMatrix((s32 *)0x1F800000);
        gte_ldv0(&gEspCurrent->Mov);
        gte_rtv0();
        gte_stlvnl((s32 *)0x1F800020);
        scratch = (s32 *)0x1F800000;
        outVec = (s32 *)0x1F800020;
        ((EspVec8_894 *)0x1F80002C)->x = gEspCurrent->Vec2C.x + outVec[0];
        ((EspVec8_894 *)0x1F80002C)->y = gEspCurrent->Vec2C.y + scratch[9];
        ((EspVec8_894 *)0x1F80002C)->z = gEspCurrent->Vec2C.z + scratch[10];
        gte_SetRotMatrix(gEspCurrent->Rot.w);
        gte_ldv0((void *)0x1F80002C);
        gte_rtv0();
        gte_stlvnl((s32 *)0x1F800020);
        gEspCurrent->Pos.x = gEspCurrent->Rot.w[5] + outVec[0];
        gEspCurrent->Pos.y = gEspCurrent->Rot.w[6] + scratch[9];
        gEspCurrent->Pos.z = gEspCurrent->Rot.w[7] + scratch[10];
    } else {
        RotMatrixY(gEspCurrent->f22, (void *)0x1F800000);
        gte_SetRotMatrix((s32 *)0x1F800000);
        gte_ldv0(&gEspCurrent->Mov);
        gte_rtv0();
        gte_stlvnl((s32 *)0x1F800020);
        scratch = (s32 *)0x1F800000;
        outVec = (s32 *)0x1F800020;
        gEspCurrent->Pos.x = outVec[0];
        gEspCurrent->Pos.y = scratch[9];
        gEspCurrent->Pos.z = scratch[10];
        gte_SetRotMatrix(gEspCurrent->Rot.w);
        gte_ldv0(&gEspCurrent->Vec2C);
        gte_rtv0();
        gte_stlvnl((s32 *)0x1F800020);
        gEspCurrent->Pos.x += gEspCurrent->Rot.w[5] + outVec[0];
        gEspCurrent->Pos.y += gEspCurrent->Rot.w[6] + scratch[9];
        gEspCurrent->Pos.z += gEspCurrent->Rot.w[7] + scratch[10];
    }
}
