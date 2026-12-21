/* identical to func_80055260 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    s32 X;
    s32 Y;
    s32 Z;
    u16 W;
    u16 D;
    s16 Ofs_x;
    s16 Ofs_z;
    s16 Ofs_y;
    u16 At_w;
    u16 At_d;
    u16 At_h;
    s16 Atw_x;
    s16 Atw_z;
} AT_DATA;

typedef struct {
    s32 Be_flg;
    u8 pad[0xA8];
} PARTS_W;

typedef struct {
    s32 Be_flg;
    u8 pad04[4];
    u8 Id;
    u8 pad09[7];
    s32 Attribute;
    u8 pad14[0x24];
    s32 Pos_x;
    s32 Pos_y;
    s32 Pos_z;
    u8 pad44[0x30];
    s16 Cdir_x;
    s16 Cdir_y;
    s16 Cdir_z;
    u8 pad7A[6];
    void *pSuper;
    AT_DATA Atd[4];
    u8 Tpage;
    u8 Clut;
    u8 nFloor;
    u8 Parts_num;
    void *pKan_t_ptr;
    s16 Water;
    u16 Type;
    u8 pad110[0x3C];
    PARTS_W Parts;
} OBJ_MODEL_WORK;

typedef struct {
    u8 Opcode;
    u8 Om_no;
    u8 Id;
    u8 Cc_ctr;
    u8 Cc_wait;
    u8 Cc_num;
    u8 nFloor;
    u8 Super;
    u16 Type;
    u16 Be_flg;
    s16 Attribute;
    s16 Pos_x;
    s16 Pos_y;
    s16 Pos_z;
    s16 Cdir_x;
    s16 Cdir_y;
    s16 Cdir_z;
    s16 Ofs_x;
    s16 Ofs_y;
    s16 Ofs_z;
    s16 At_w;
    s16 At_h;
    s16 At_d;
} OBJ_MODEL_SET;

typedef struct {
    u8 pad0[0x213C];
    void *f213C;
    u8 pad2140[0x18F4];
    u8 f3A34[8];
    u8 pad3A3C[0x1F0];
    s32 *tbl_3C2C[64];
    u8 pad3D2C[0x410];
    OBJ_MODEL_WORK Ob_model[4];
} GAME;

typedef struct {
    u8 pad0[0x1C];
    OBJ_MODEL_SET *Data;
} SCE;

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    u8 pad4[0x44];
    OBJ_MODEL_WORK *pOm;
} OM_LOCK;

void setupRoomObjectModel(s32 arg0, s32 arg1);
void omaSetAt(OBJ_MODEL_WORK *pOm);
void RotMatrix(void *arg0, void *arg1);
void ComposeMatrix(void *arg0, void *arg1, void *arg2);
extern GAME gGpuWork[];
extern OBJ_MODEL_WORK *g_objModelWorkTop[];
extern u8 gIdentityMatrix[];
extern u8 g_omLockCount[];

/**
 * Applies one OBJ_MODEL_SET entry to the OBJ_MODEL_WORK slot it selects: copies id, floor, type,
 * transform, hit-box and attack data, points the super matrix at the requested source, loads the
 * entry's TMD model when needed, builds the rotation and compose matrices and queues an OM_LOCK when
 * requested, then advances the SCE cursor to the next entry. Returns 1.
 */
s32 setupSceObjectModel(SCE *pSce) {
    OBJ_MODEL_WORK *pOm;
    GAME *pGame = &gGpuWork[0];
    u32 Om_no;
    u32 superMode;
    u8 superFlags;
    s32 *pTmd;
    OBJ_MODEL_SET *pSet;
    s32 tmpA;
    s32 tmpB;
    s32 tmpC;
    s32 Pos_z;
    OM_LOCK *pLock;
    s32 loadedTmd;

    pSet = pSce->Data;
    tmpA = pSet->Id;
    tmpB = pSet->nFloor;
    Om_no = pSet->Om_no;
    tmpC = pSet->Type;
    pOm = &pGame->Ob_model[Om_no];
    pOm->Id = tmpA;
    pOm->nFloor = tmpB;
    pOm->Type = tmpC;
    superFlags = pSet->Super;
    if (pOm->Be_flg) {
        pOm->Be_flg = 0;
    } else {
        pOm->Be_flg = (s16)(pSet->Be_flg | 1);
    }
    if (g_objModelWorkTop[0] < pOm + 1) {
        g_objModelWorkTop[0] = pOm + 1;
    }
    tmpA = pSet->Attribute;
    tmpB = pSet->Pos_x;
    tmpC = pSet->Pos_y;
    Pos_z = pSet->Pos_z;
    pOm->Attribute = tmpA;
    pOm->Pos_x = tmpB;
    pOm->Pos_y = tmpC;
    pOm->Pos_z = Pos_z;
    if (tmpA & 0x20) {
        pOm->Be_flg &= ~1;
    }
    tmpA = pSet->Cdir_x;
    tmpB = pSet->Cdir_y;
    tmpC = pSet->Cdir_z;
    do { pOm->Cdir_x = tmpA;
    pOm->Cdir_y = tmpB;
    pOm->Cdir_z = tmpC;
    tmpA = pSet->Ofs_x;
    tmpB = pSet->Ofs_y;
    tmpC = pSet->Ofs_z;
    Pos_z = 1;
    pOm->Atd[0].Ofs_x = tmpA;
    pOm->Atd[0].Ofs_y = tmpB;
    pOm->Atd[0].Ofs_z = tmpC; } while (0);
    tmpA = pSet->At_w;
    tmpB = pSet->At_h;
    tmpC = pSet->At_d;
    pOm->Atd[0].At_w = tmpA;
    pOm->Atd[0].At_h = tmpB;
    pOm->Atd[0].At_d = tmpC;
    pOm->Parts.Be_flg = Pos_z;
    superMode = superFlags & 0xC0;
    switch (superMode) {
    case 0:
        pOm->pSuper = gIdentityMatrix;
        break;
    case 0x40:
        pOm->pSuper = pGame->f3A34;
        break;
    case 0x80:
        pOm->pSuper = (void *)((s32)pGame->tbl_3C2C[superFlags & 0x3F] + 0x24);
        break;
    case 0xC0:
        pOm->pSuper = (void *)((u8 *)&pGame->Ob_model[superFlags & 0x3F] + 0x54);
        break;
    }
    pTmd = pGame->f213C;
    loadedTmd = *(s32 *)((u8 *)(*(s32 *)((u8 *)pTmd + 0x30)) + Om_no * 8 + 4);
    if (loadedTmd != (s32)pTmd) {
        setupRoomObjectModel(Om_no, loadedTmd);
    } else {
        pOm->Be_flg = 0;
    }
    RotMatrix((u8 *)pOm + 0x74, (u8 *)pOm + 0x24);
    ComposeMatrix(pOm->pSuper, (u8 *)pOm + 0x24, (u8 *)pOm + 0x54);
    tmpA = pSet->Cc_ctr;
    tmpB = pSet->Cc_wait;
    tmpC = pSet->Cc_num;
    if (tmpA & 0xC0) {
        pLock = (OM_LOCK *)((g_omLockCount) - 0x8EA + (g_omLockCount)[0] * 0x4C);
        pLock->f0 = tmpA;
        pLock->f2 = tmpB;
        pLock->f3 = tmpC;
        pLock->f1 = 0;
        pLock->pOm = pOm;
        (g_omLockCount)[0] += 1;
    }
    omaSetAt(pOm);
    pSce->Data = (OBJ_MODEL_SET *)((u8 *)pSet + 0x26);
    return 1;
}
