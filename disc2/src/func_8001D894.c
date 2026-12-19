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

extern EspWork894 *D_800DCB88;
extern s32 D_8009DB00[];
void func_8008E86C(s32 arg0, void *arg1);

void func_8001D894(void) {
    s32 *pScr;
    s32 *pOut;
    if ((D_800DCB88->Be_flg & 0x800) != 0) {
        D_800DCB88->Rot = *D_800DCB88->pRotSrc;
    }
    *(EspMat894 *)0x1F800000 = *(EspMat894 *)D_8009DB00;
    *(s32 *)&D_800DCB88->PrevPos = *(s32 *)&D_800DCB88->Pos;
    D_800DCB88->PrevPos.z = D_800DCB88->Pos.z;
    if ((D_800DCB88->Be_flg & 0x400) != 0) {
        gte_SetRotMatrix((s32 *)0x1F800000);
        gte_ldv0(&D_800DCB88->Mov);
        gte_rtv0();
        gte_stlvnl((s32 *)0x1F800020);
        pScr = (s32 *)0x1F800000;
        pOut = (s32 *)0x1F800020;
        ((EspVec8_894 *)0x1F80002C)->x = D_800DCB88->Vec2C.x + pOut[0];
        ((EspVec8_894 *)0x1F80002C)->y = D_800DCB88->Vec2C.y + pScr[9];
        ((EspVec8_894 *)0x1F80002C)->z = D_800DCB88->Vec2C.z + pScr[10];
        gte_SetRotMatrix(D_800DCB88->Rot.w);
        gte_ldv0((void *)0x1F80002C);
        gte_rtv0();
        gte_stlvnl((s32 *)0x1F800020);
        D_800DCB88->Pos.x = D_800DCB88->Rot.w[5] + pOut[0];
        D_800DCB88->Pos.y = D_800DCB88->Rot.w[6] + pScr[9];
        D_800DCB88->Pos.z = D_800DCB88->Rot.w[7] + pScr[10];
    } else {
        func_8008E86C(D_800DCB88->f22, (void *)0x1F800000);
        gte_SetRotMatrix((s32 *)0x1F800000);
        gte_ldv0(&D_800DCB88->Mov);
        gte_rtv0();
        gte_stlvnl((s32 *)0x1F800020);
        pScr = (s32 *)0x1F800000;
        pOut = (s32 *)0x1F800020;
        D_800DCB88->Pos.x = pOut[0];
        D_800DCB88->Pos.y = pScr[9];
        D_800DCB88->Pos.z = pScr[10];
        gte_SetRotMatrix(D_800DCB88->Rot.w);
        gte_ldv0(&D_800DCB88->Vec2C);
        gte_rtv0();
        gte_stlvnl((s32 *)0x1F800020);
        D_800DCB88->Pos.x += D_800DCB88->Rot.w[5] + pOut[0];
        D_800DCB88->Pos.y += D_800DCB88->Rot.w[6] + pScr[9];
        D_800DCB88->Pos.z += D_800DCB88->Rot.w[7] + pScr[10];
    }
}
