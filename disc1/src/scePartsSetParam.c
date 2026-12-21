typedef struct ScePartsCmd {
    /* 0x00 */ u16 opcode;
    /* 0x02 */ s8 index;  /* which PARTS_W entry to update */
    /* 0x03 */ s8 member; /* which PARTS_W field to write */
    /* 0x04 */ u16 value;
} ScePartsCmd;

/* Partial PARTS_W view: one part record, 0xAC bytes, of the enemy's part list.
 * Offsets follow the verified PARTS_W layout (Be_flg@0, Cdir@0x68, Poly_rgb@0x70). */
typedef struct PartsWork {
    /* 0x00 */ u16 Be_flgLo; /* low half of Be_flg */
    /* 0x02 */ u16 Be_flgHi; /* high half of Be_flg */
    /* 0x04 */ u8 pad04[0x64];
    /* 0x68 */ s16 Cdir_x;
    /* 0x6A */ s16 Cdir_y;
    /* 0x6C */ s16 Cdir_z;
    /* 0x6E */ u8 pad6E[2];
    /* 0x70 */ u16 Poly_rg;  /* Poly_rgb: red/green half */
    /* 0x72 */ u8 Poly_b;    /* Poly_rgb: blue byte */
    /* 0x73 */ u8 Poly_cd;
    /* 0x74 */ u8 pad74[0x38];
} PartsWork;

/* Partial ENEMY_WORK view: the part array hangs off it at 0x198. */
typedef struct EnemyWorkParts {
    /* 0x000 */ u8 pad00[0x198];
    /* 0x198 */ PartsWork *pSinParts;
} EnemyWorkParts;

/* SCE task block: command stream pointer at 0x1C, work block at 0x154. */
typedef struct SceTask {
    /* 0x00 */ u8 pad00[0x1C];
    /* 0x1C */ ScePartsCmd *data;
    /* 0x20 */ u8 pad20[0x134];
    /* 0x154 */ EnemyWorkParts *work;
} SceTask;

/**
 * Applies one SCE part-parameter command: the 6-byte command at the task's data
 * stream carries a part index, a member selector and a u16 value, which is
 * written into that part's PARTS_W entry (flags, polygon colour or direction).
 * Advances the stream by one command and returns 1.
 */
s32 scePartsSetParam(SceTask *pTask) {
    ScePartsCmd *pCmd = pTask->data;
    EnemyWorkParts *pWork = pTask->work;
    PartsWork *pPart = (PartsWork *)((u8 *)pWork->pSinParts + pCmd->index * sizeof(PartsWork));
    u16 value = pCmd->value;

    switch (pCmd->member) {
    case 2:
        pPart->Be_flgLo = value;
        break;
    case 3:
        pPart->Be_flgHi = value;
        break;
    case 0:
        pPart->Poly_rg = value;
        break;
    case 1:
        pPart->Poly_b = value;
        break;
    case 4:
        pPart->Cdir_x = value;
        break;
    case 5:
        pPart->Cdir_y = value;
        break;
    case 6:
        pPart->Cdir_z = value;
        break;
    }
    pTask->data++;
    return 1;
}
