void PutDrawEnvPacket(void *arg0, void *arg1);
extern s32 gPutDrawEnvFmt;
extern void (*gGpuPrintf)(s32 *arg0, u8 *arg1);
extern u8 gDebugPrintLevel[];

typedef struct {
    char pad0[8];
    void (*m8)(s32 arg0, void *arg1, s32 arg2, s32 arg3);
    char padC[0xC];
    s32 m18;
} D_800B26F8_struct;
extern D_800B26F8_struct *pGpuJumpTable;

typedef struct {
    s32 m0;
    s32 m4;
    s32 m8;
    s32 mC;
} Block;

typedef struct {
    s32 m0;
    s32 m4;
    s32 m8;
} Tail;

typedef struct {
    char pad0[0x1C];
    s32 m1C;
} ArgStruct;

/**
 * Builds the GPU draw-environment packet inside a DRAWENV, sets its tag, hands it to the GPU transfer
 * routine, and copies the DRAWENV into the debug state buffer. When the debug print level is at least
 * 2 it also prints the environment address.
 */
u8 *sendDrawEnvPacket(ArgStruct *arg0) {
    u8 *p;
    void *drEnv;
    Block *src;
    Block *dst;

    p = &gDebugPrintLevel[0];
    __repair_rows: {
        if (*p >= 2) {
            gGpuPrintf(&gPutDrawEnvFmt, (u8 *)arg0);
        }
    }
if (0) goto __repair_rows;
    drEnv = &arg0->m1C;
    PutDrawEnvPacket(drEnv, arg0);
    arg0->m1C |= 0xFFFFFF;
    pGpuJumpTable->m8(pGpuJumpTable->m18, drEnv, 0x40, 0);
    p += 0xE;
    dst = (Block *)p;
    src = (Block *)arg0;
    do {
        *dst = *src;
        src++;
        dst++;
    } while (src != (Block *)arg0 + 5);
    *(Tail *)dst = *(Tail *)src;
    return (u8 *)arg0;
}
