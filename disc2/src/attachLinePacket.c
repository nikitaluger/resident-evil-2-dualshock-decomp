/* identical to attachLinePacket in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern char gGpuWork[];
extern u8 gDrawBufferId;
extern char gLineScreenScratch[];

/* Attaches a line packet to an ordering table: selects the OT slot for the given OT number/priority/draw buffer, links the line-screen null entry into it, and writes back pointers so the line screen can traverse the OT chain. */ void attachLinePacket(u32 otNo, u32 prio) {
    s8 *gp;
    s8 *line;
    s32 *otEntry;
    s32 *nullEntry;
    u32 drawId;

    gp = (s8 *)gGpuWork;
    line = (s8 *)gLineScreenScratch;
    drawId = gDrawBufferId;
    switch (otNo) {
    case 0:
        otEntry = (s32 *)(gp + (drawId << 5) + prio * 4);
        break;
    case 1:
        otEntry = (s32 *)(gp + 0x44 + (drawId << 12) + prio * 4);
        break;
    case 2:
        otEntry = (s32 *)(gp + 0x2048 + (drawId << 6) + prio * 4);
        break;
    }
    nullEntry = (s32 *)(line + 0x2D10 + drawId * 4);
    *nullEntry = (*nullEntry & 0xFF000000) | (*otEntry & 0xFFFFFF);
    *otEntry = (*otEntry & 0xFF000000) | ((s32)nullEntry & 0xFFFFFF);
    M2C_FIELD(line, s32 *, 4) = *nullEntry;
    M2C_FIELD(line, s32 **, 8) = nullEntry;
    M2C_FIELD(line, s32 **, 0xC) = otEntry;
}
