/* identical to func_80090064 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_BITS_F32(expr) (m2c_bits = (u32)(expr), *(f32 *)&m2c_bits)
extern u32 m2c_bits;
#define M2C_PTR_FROM_F32(type, expr) ((type)(m2c_fbits = (expr), *(u32 *)&m2c_fbits))
extern f32 m2c_fbits;
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

extern M2C_UNK gGpuFmtGraphReverse;
extern void *gGpuJumpTable;
extern M2C_UNK (*g_gpuDebugPrintf)(M2C_UNK *, s32);
extern u8 gGpuEnv[];
extern u8 gGpuDebugReverse;

/* Sets the GPU drawing graph, remembers the previous one, and returns the previous graph value. */ u8 setGpuGraphReverse(s32 graph) {
    s32 cmd;
    s32 newGraph;
    u8 temp_s2;

    temp_s2 = gGpuEnv[3];
    if ((u8) gGpuEnv[2] >= 2U) {
        g_gpuDebugPrintf(&gGpuFmtGraphReverse, graph);
    }
    gGpuEnv[3] = graph;
    cmd = M2C_FIELD(gGpuJumpTable, s32 (**)(M2C_UNK), 0x28)(8);
    cmd |= (gGpuEnv[3] != 0) ? (s32) (0x08000080) : (s32) (0x08000000);
    M2C_FIELD(gGpuJumpTable, M2C_UNK (**)(s32), 0x10)(cmd);
    if (gGpuEnv[0] == 2) {
        void *temp_v1;
        temp_v1 = gGpuJumpTable;
        newGraph = 0x20000504;
        if (gGpuDebugReverse != 0) {
            newGraph = 0x20000501;
        }
        M2C_FIELD(temp_v1, M2C_UNK (**)(s32), 0x10)(newGraph);
    }
    return temp_s2;
}
