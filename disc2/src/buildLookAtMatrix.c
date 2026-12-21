/* identical to func_80076CB0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} VEC3;

extern MATRIX gIdentityMatrix;
extern MATRIX gCameraMatrix;

s32 isqrt(s32 arg0);
void func_8008D8EC(MATRIX *arg0, MATRIX *arg1);
void func_8008D78C(MATRIX *arg0, VEC3 *arg1, s32 *arg2);

/**
 * Builds the camera view matrix from an eye position and a look-at target by
 * composing pitch/yaw rotations and translating by the negated eye position.
 */
void buildLookAtMatrix(VEC3 *eye, VEC3 *target) {
    MATRIX rot;
    VEC3 negEye;
    s32 dx;
    s32 dy;
    s32 dz;
    s32 dist;
    s32 horizDist;
    s32 sinPitch;
    s32 cosPitch;

    gCameraMatrix = gIdentityMatrix;
    dx = target->x - eye->x;
    dy = target->y - eye->y;
    dz = target->z - eye->z;
    dist = isqrt(dx * dx + dy * dy + dz * dz);
    sinPitch = (dy << 12) / dist;
    horizDist = isqrt(dx * dx + dz * dz);
    cosPitch = (horizDist << 12) / dist;

    rot = gIdentityMatrix;
    rot.m[1][1] = (s16)cosPitch;
    rot.m[2][2] = (s16)cosPitch;
    rot.m[1][2] = (s16)-sinPitch;
    rot.m[2][1] = (s16)sinPitch;
    func_8008D8EC(&gCameraMatrix, &rot);

    if (horizDist != 0) {
        s32 sinYaw;
        s32 cosYaw;
        cosYaw = (dz << 12) / horizDist;
        sinYaw = (dx << 12) / horizDist;
        rot = gIdentityMatrix;
        rot.m[0][0] = (s16)cosYaw;
        rot.m[2][2] = (s16)cosYaw;
        rot.m[0][2] = (s16)-sinYaw;
        rot.m[2][0] = (s16)sinYaw;
        func_8008D8EC(&gCameraMatrix, &rot);
    }

    negEye.x = -eye->x;
    negEye.y = -eye->y;
    negEye.z = -eye->z;
    func_8008D78C(&gCameraMatrix, &negEye, &gCameraMatrix.t[0]);
}
