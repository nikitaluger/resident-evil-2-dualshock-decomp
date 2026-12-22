/* identical to func_8004618C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

s32 getDirectionAngle(s32, s32, s32, s32);
s32 checkAngleDiff(s32, s16, s16, s32 *);
u32 isqrt(s32, s32);
extern void *gGpuWork[];
extern void *gCurrentActor;
extern u8 gActorCount;

/* Scans active actors and returns the nearest one within a direction cone (angle tolerance arg3) and max distance (arg2), measured from the arg0 position; returns gCurrentActor when none qualifies */ void *findNearestActorInCone(void *pos, s16 dirY, u32 maxDist, s16 angleTol) {
    s32 dx;
    s32 dx2;
    s16 angle;
    s32 distSqX;
    s32 dz;
    u32 dist;
    u32 bestDist;
    void **actor;
    void **gameWorkBase;
    void *actorWork;
    void *bestActor;

    bestActor = NULL;
    gameWorkBase = gGpuWork;
    if (gActorCount != 0) {
        bestDist = maxDist;
        actor = gameWorkBase + 0xF0D;
        do {
            actorWork = *actor;
            if ((M2C_FIELD(actorWork, s32 *, 0) & 1) && !(M2C_FIELD(actorWork, u16 *, 0x10E) & 0xE000)) {
                dx2 = M2C_FIELD(pos, s32 *, 0) - M2C_FIELD(actorWork, s32 *, 0x38);
                distSqX = dx2 * dx2;
                dz = M2C_FIELD(pos, s32 *, 8) - M2C_FIELD(actorWork, s32 *, 0x40);
                dx = dx2;
                dist = isqrt(distSqX + (dz * dz), distSqX);
                angle = getDirectionAngle(M2C_FIELD(pos, s32 *, 0), M2C_FIELD(pos, s32 *, 8), M2C_FIELD(actorWork, s32 *, 0x38), M2C_FIELD(actorWork, s32 *, 0x40));
                if ((M2C_FIELD(actorWork, s16 *, 0x156) >= 0) && (checkAngleDiff(angle, dirY, angleTol, &dx) == 0) && (dist < bestDist)) {
                    bestDist = dist;
                    bestActor = actorWork;
                }
              actor += 1;
            }
            else
            {
              actor += 1;
            }
        } while (actor != M2C_FIELD(gameWorkBase, void **, 0x214C));
        if (bestActor != NULL) {
            return bestActor;
        }
    }
    return gCurrentActor;
}
