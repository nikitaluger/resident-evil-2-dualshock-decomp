/* SCE (scenario event) command executor for "em" tasks and the per-kind
 * parameter tables it selects from. */

typedef struct {
    u8 pad0[0x1C];
    u8 *Data;           /* 0x1C: command stream */
    u8 pad20[0x134];
    void *pWork;        /* 0x154: SceWork */
} SceTask;

typedef struct {
    u8 pad0[4];
    u8 routine;         /* 0x04: routine id, always 4 */
    u8 mode;            /* 0x05: mode of the last executed command */
    u16 pad6;
    u8 kind;            /* 0x08: kind, indexes the mode's table */
    u8 pad9[0x1C4 - 9];
    u16 arg0;           /* 0x1C4: command parameter */
    u16 arg1;           /* 0x1C6: command parameter */
    u8 pad1C8[3];
    u8 arg2;            /* 0x1CB: command parameter byte */
    u16 flags;          /* 0x1CC: state flags; bit 2 = routine already set */
    u8 pad1CE[6];
    u16 free0;          /* 0x1D4: per-kind value from the mode table */
    u16 free1;          /* 0x1D6: cleared by every command */
    u16 work0;          /* 0x1D8: copy of arg0 */
    u16 work1;          /* 0x1DA: copy of arg1 */
} SceWork;

typedef struct {
    u8 v;
    u8 alt;
} TblEnt;

extern TblEnt gSceTbl04[];
extern TblEnt gSceTbl05[];
extern TblEnt gSceTbl07[];
extern TblEnt gSceTbl08[];
extern TblEnt gSceTbl09[];

/**
 * Executes one SCE command for an "em" task: byte 2 of the command stream is the mode. The work
 * entry's routine word is restarted (routine 4 plus the new mode) when the mode changed or the entry
 * is not already running (flags bit 2), and a per-kind parameter is copied from the mode's table
 * into free0. The remaining command bytes are latched into the work entry, the data pointer
 * advances by 8 and the function returns 1.
 */
int sceExecCommand(SceTask *pTask) {
    u8 *pCmd;
    SceWork *pWork;
    u32 mode;
    u32 kind;

    pCmd = pTask->Data;
    pWork = (SceWork *) pTask->pWork;
    kind = pWork->kind;
    mode = pCmd[2];
    if (!(pWork->flags & 4) || pWork->mode != mode) {
        /* pack routine 4 and the mode into the routine word */
        *(u32 *) &pWork->routine = (mode << 8) | 4;
    }
    if (kind < 0x10) {
        switch (mode) {
        case 4:
        case 0x12:
            pWork->free0 = gSceTbl04[kind + 0x10].v;
            break;
        case 5:
            pWork->free0 = gSceTbl05[kind + 0x10].v;
            break;
        case 7:
            pWork->free0 = gSceTbl07[kind + 0x10].v;
            break;
        case 8:
            pWork->free0 = gSceTbl08[kind + 0x10].v;
            break;
        case 9:
            pWork->free0 = gSceTbl09[kind + 0x10].v;
            break;
        }
    } else {
        switch (mode) {
        case 4:
        case 0x12:
            pWork->free0 = gSceTbl04[kind - 0x40].v;
            break;
        case 5:
            pWork->free0 = gSceTbl05[kind - 0x40].v;
            break;
        case 7:
            pWork->free0 = gSceTbl07[kind - 0x40].v;
            break;
        case 8:
            pWork->free0 = gSceTbl08[kind - 0x40].v;
            break;
        case 9:
            pWork->free0 = gSceTbl09[kind - 0x40].v;
            break;
        }
    }
    pWork->arg2 = pCmd[3];
    pWork->flags = 0;
    pWork->free1 = 0;
    pWork->arg0 = *(u16 *) (pCmd + 4);
    pWork->arg1 = *(u16 *) (pCmd + 6);
    pWork->work0 = pWork->arg0;
    pWork->work1 = pWork->arg1;
    pTask->Data = pCmd + 8;
    return 1;
}
