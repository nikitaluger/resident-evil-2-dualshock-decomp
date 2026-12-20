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
extern MATRIX GsWSMATRIX;

s32 SquareRoot0(s32 arg0);
void func_8008D934(MATRIX *arg0, MATRIX *arg1);
void func_8008D7D4(MATRIX *arg0, VEC3 *arg1, s32 *arg2);

/**
 * Builds the world-space view matrix to look from `eye` toward `target`,
 * combining pitch/yaw rotation and the inverse camera translation.
 */
void setLookAtViewMatrix(VEC3 *eye, VEC3 *target) {
    MATRIX rot;
    VEC3 negEye;
    s32 deltaX;
    s32 deltaY;
    s32 deltaZ;
    s32 distance;
    s32 horizontalDist;
    s32 sinPitch;
    s32 cosPitch;

    GsWSMATRIX = gIdentityMatrix;
    deltaX = target->x - eye->x;
    deltaY = target->y - eye->y;
    deltaZ = target->z - eye->z;
    distance = SquareRoot0(deltaX * deltaX + deltaY * deltaY + deltaZ * deltaZ);
    sinPitch = (deltaY << 12) / distance;
    horizontalDist = SquareRoot0(deltaX * deltaX + deltaZ * deltaZ);
    cosPitch = (horizontalDist << 12) / distance;

    rot = gIdentityMatrix;
    rot.m[1][1] = (s16)cosPitch;
    rot.m[2][2] = (s16)cosPitch;
    rot.m[1][2] = (s16)-sinPitch;
    rot.m[2][1] = (s16)sinPitch;
    func_8008D934(&GsWSMATRIX, &rot);

    if (horizontalDist != 0) {
        s32 sinYaw;
        s32 cosYaw;
        cosYaw = (deltaZ << 12) / horizontalDist;
        sinYaw = (deltaX << 12) / horizontalDist;
        rot = gIdentityMatrix;
        rot.m[0][0] = (s16)cosYaw;
        rot.m[2][2] = (s16)cosYaw;
        rot.m[0][2] = (s16)-sinYaw;
        rot.m[2][0] = (s16)sinYaw;
        func_8008D934(&GsWSMATRIX, &rot);
    }

    negEye.x = -eye->x;
    negEye.y = -eye->y;
    negEye.z = -eye->z;
    func_8008D7D4(&GsWSMATRIX, &negEye, &GsWSMATRIX.t[0]);
}
