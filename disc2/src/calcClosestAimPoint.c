struct RotationMatrix {
    u8 pad[0x20];
};

struct SVec3 {
    s16 x;
    s16 y;
    s16 z;
};

struct ProjectedVec {
    u16 x;
    u16 pad2;
    u16 y;
    u16 pad6;
};

struct ActorWork {
    u8 pad0[0x38];
    s32 posX;   /* 0x38 */
    u8 pad3C[4];
    s32 posZ;   /* 0x40 */
};

extern struct ActorWork *gCurrentActor;
extern s32 doorSoundPos;   /* player work X position */
extern s32 gPlayerPosZ;   /* player work Z position */
extern u16 gPlayerCdirY; /* player facing angle, Y axis */

void RotMatrix(struct SVec3 *angles, struct RotationMatrix *matrix);
void ApplyMatrix(struct RotationMatrix *matrix, struct SVec3 *vec, struct ProjectedVec *out);
u32 isqrt(s32 value, struct ActorWork *actor, s32 dxSquared);

/**
 * Chooses the closer of two candidate aim points around the player.
 *
 * For each of two relative angles it builds a rotation matrix from the player's
 * facing angle, rotates the (radius, 0, 0) offset, and adds the player position.
 * It then measures how far each candidate lies from the actor in gCurrentActor, writes
 * the nearer candidate's X/Z to pOut and returns that distance.
 */
u32 calcClosestAimPoint(s16 radius, s32 angleA, s32 angleB, void *pOut) {
    struct RotationMatrix matrix;
    struct SVec3 angles;
    struct SVec3 offset;
    struct ProjectedVec candidateA;
    struct ProjectedVec candidateB;
    s32 dx;
    s32 dz;
    u32 distA;
    u32 distB;

    angles.z = 0;
    angles.x = 0;
    angles.y = gPlayerCdirY + angleA;
    RotMatrix(&angles, &matrix);
    offset.x = radius;
    offset.z = 0;
    offset.y = 0;
    ApplyMatrix(&matrix, &offset, &candidateA);
    dx = (s16) (gCurrentActor->posX - (candidateA.x + doorSoundPos));
    dz = (s16) (gCurrentActor->posZ - (candidateA.y + gPlayerPosZ));
    distA = isqrt(dx * dx + dz * dz, gCurrentActor, dx * dx);
    angles.y = gPlayerCdirY + angleB;
    RotMatrix(&angles, &matrix);
    ApplyMatrix(&matrix, &offset, &candidateB);
    dx = (s16) (gCurrentActor->posX - (candidateB.x + doorSoundPos));
    dz = (s16) (gCurrentActor->posZ - (candidateB.y + gPlayerPosZ));
    distB = isqrt(dx * dx + dz * dz, gCurrentActor, dx * dx);
    *(s16 *) pOut = candidateA.x + doorSoundPos;
    *(s16 *) ((s8 *) pOut + 4) = candidateA.y + gPlayerPosZ;
    if (distB < distA) {
        *(s16 *) pOut = candidateB.x + doorSoundPos;
        distA = distB;
        *(s16 *) ((s8 *) pOut + 4) = candidateB.y + gPlayerPosZ;
    }
    return distA;
}
