void putSpritePacket(void *arg0, void *arg1);
extern s32 gPutDrawEnvFormat;
extern void (*g_gpuDebugPrintf)(s32 *arg0, u8 *arg1);
extern u8 gDebugLevel[];

typedef struct {
    char pad0[8];
    void (*send)(s32 arg0, void *arg1, s32 arg2, s32 arg3);
    char padC[0xC];
    s32 arg;
} GpuJumpTable;
extern GpuJumpTable *gGpuJumpTable;

typedef struct {
    s32 w0;
    s32 w1;
    s32 w2;
    s32 w3;
} Copy16;

typedef struct {
    s32 w0;
    s32 w1;
    s32 w2;
} Copy12;

typedef struct {
    char pad0[0x1C];
    s32 tag;
} SpriteWork;

/**
 * Builds and submits the GPU packet for one 2D sprite work: putSpritePacket
 * fills the packet area, its tag is terminated, and 0x40 bytes are sent to the
 * GPU through the jump table.  At debug level 2 or more it prints the draw
 * environment address, and it always keeps a copy of the whole 0x5C-byte work
 * in the debug buffer.
 */
u8 *submitSpritePacket(SpriteWork *work) {
    u8 *debug;
    void *packet;
    Copy16 *src;
    Copy16 *dst;

    debug = &gDebugLevel[0];
    __repair_rows: {
        if (*debug >= 2) {
            g_gpuDebugPrintf(&gPutDrawEnvFormat, (u8 *)work);
        }
    }
if (0) goto __repair_rows;
    packet = &work->tag;
    putSpritePacket(packet, work);
    work->tag |= 0xFFFFFF;
    gGpuJumpTable->send(gGpuJumpTable->arg, packet, 0x40, 0);
    debug += 0xE;
    dst = (Copy16 *)debug;
    src = (Copy16 *)work;
    do {
        *dst = *src;
        src++;
        dst++;
    } while (src != (Copy16 *)work + 5);
    *(Copy12 *)dst = *(Copy12 *)src;
    return (u8 *)work;
}
