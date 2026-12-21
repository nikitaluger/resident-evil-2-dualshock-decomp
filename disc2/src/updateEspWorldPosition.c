/* identical to func_8001D894 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern EspWork894 *gEspWork;
extern s32 gIdentityMatrix[];
void RotMatrixY(s32 arg0, void *arg1);

/**
 * Updates the current ESP work item's world position from its movement/offset vectors.
 * Uses the GTE to rotate vectors by either a Y-rotation or the attached rotation matrix,
 * storing the previous position before computing the new one.
 */
void updateEspWorldPosition(void) {
    s32 *scratch;
    s32 *out;

    if ((gEspWork->Be_flg & 0x800) != 0) {
        gEspWork->Rot = *gEspWork->pRotSrc;
    }
    *(EspMat894 *)0x1F800000 = *(EspMat894 *)gIdentityMatrix;
    *(s32 *)&gEspWork->PrevPos = *(s32 *)&gEspWork->Pos;
    gEspWork->PrevPos.z = gEspWork->Pos.z;
    if ((gEspWork->Be_flg & 0x400) != 0) {
        gte_SetRotMatrix((s32 *)0x1F800000);
        gte_ldv0(&gEspWork->Mov);
        gte_rtv0();
        gte_stlvnl((s32 *)0x1F800020);
        scratch = (s32 *)0x1F800000;
        out = (s32 *)0x1F800020;
        ((EspVec8_894 *)0x1F80002C)->x = gEspWork->Vec2C.x + out[0];
        ((EspVec8_894 *)0x1F80002C)->y = gEspWork->Vec2C.y + scratch[9];
        ((EspVec8_894 *)0x1F80002C)->z = gEspWork->Vec2C.z + scratch[10];
        gte_SetRotMatrix(gEspWork->Rot.w);
        gte_ldv0((void *)0x1F80002C);
        gte_rtv0();
        gte_stlvnl((s32 *)0x1F800020);
        gEspWork->Pos.x = gEspWork->Rot.w[5] + out[0];
        gEspWork->Pos.y = gEspWork->Rot.w[6] + scratch[9];
        gEspWork->Pos.z = gEspWork->Rot.w[7] + scratch[10];
    } else {
        RotMatrixY(gEspWork->f22, (void *)0x1F800000);
        gte_SetRotMatrix((s32 *)0x1F800000);
        gte_ldv0(&gEspWork->Mov);
        gte_rtv0();
        gte_stlvnl((s32 *)0x1F800020);
        scratch = (s32 *)0x1F800000;
        out = (s32 *)0x1F800020;
        gEspWork->Pos.x = out[0];
        gEspWork->Pos.y = scratch[9];
        gEspWork->Pos.z = scratch[10];
        gte_SetRotMatrix(gEspWork->Rot.w);
        gte_ldv0(&gEspWork->Vec2C);
        gte_rtv0();
        gte_stlvnl((s32 *)0x1F800020);
        gEspWork->Pos.x += gEspWork->Rot.w[5] + out[0];
        gEspWork->Pos.y += gEspWork->Rot.w[6] + scratch[9];
        gEspWork->Pos.z += gEspWork->Rot.w[7] + scratch[10];
    }
}
