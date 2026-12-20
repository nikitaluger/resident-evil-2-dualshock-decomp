void PutDrawEnvPacket(void *drEnv, void *drawEnv);
extern s32 gDrawOTagEnvFormat;
extern void (*gGpuPrintf)(s32 *format, u8 *arg1, void *arg2);
extern u8 gDebugPrintLevel[];

/* View of the GPU jump table: +8 is the command enqueuer and +0x18 the DMA
   packet sender it is handed as the callback. */
typedef struct {
    char pad0[8];
    void (*enqueueCommand)(s32 callback, void *args, s32 argSize, s32 param);
    char padC[0xC];
    s32 dmaSendPacket; /* sends a packet to GP0 through DMA2 */
} GpuDispatchTable;
extern GpuDispatchTable *pGpuJumpTable;

/* 0x5C-byte environment copy: five 16-byte units plus a 12-byte tail. */
typedef struct {
    s32 w0;
    s32 w4;
    s32 w8;
    s32 wC;
} CopyUnit16;

typedef struct {
    s32 w0;
    s32 w4;
    s32 w8;
} CopyUnit12;

/* A DRAWENV (0x1C bytes) followed by the DR_ENV command packet that
   PutDrawEnvPacket builds from it; tag links the packet into an OT. */
typedef struct {
    char drawEnv[0x1C];
    s32 tag;
} DrawEnvPacketView;

/**
 * Submits a DRAWENV to the GPU for an ordering table entry: builds the DR_ENV
 * packet from the environment, points the packet's tag at ot, queues its
 * 0x40-byte DMA transfer, and keeps a copy of the environment for the debug
 * viewer at gDebugPrintLevel + 0xE. At debug print level 2 or above it also
 * logs the call through the GPU printf handler.
 */
void DrawOTagEnv(s32 ot, DrawEnvPacketView *env) {
    u8 *debugWork;
    void *packet;
    CopyUnit16 *src;
    CopyUnit16 *dst;

    debugWork = &gDebugPrintLevel[0];
    if (*debugWork >= 2) {
        gGpuPrintf(&gDrawOTagEnvFormat, (u8 *)ot, env);
    }
    packet = &env->tag;
    PutDrawEnvPacket(packet, env);
    env->tag = (env->tag & 0xFF000000) | (ot & 0xFFFFFF);
    pGpuJumpTable->enqueueCommand(pGpuJumpTable->dmaSendPacket, packet, 0x40, 0);
    debugWork += 0xE;
    dst = (CopyUnit16 *)debugWork;
    src = (CopyUnit16 *)env;
    do {
        *dst = *src;
        src++;
        dst++;
    } while (src != (CopyUnit16 *)env + 5);
    *(CopyUnit12 *)dst = *(CopyUnit12 *)src;
}
