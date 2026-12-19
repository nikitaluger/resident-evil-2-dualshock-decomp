typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Vec3;

s16 getDirectionAngle(s32, s32, s32, s32);
void Rot_vector(s16, s16 *, s16 *);

s32 func_8001A0E0(Vec3 *arg0, Vec3 *arg1, s16 arg2) {
    s16 sp10[3];
    s32 signs;

    sp10[0] = arg2;
    sp10[2] = 0;
    sp10[1] = 0;
    signs = ((arg0->x - arg1->x) & 0x80000000) | (((arg0->z - arg1->z) & 0x80000000) >> 1);
    Rot_vector(getDirectionAngle(arg0->x, arg0->z, arg1->x, arg1->z), sp10, sp10);
    arg0->x += sp10[0];
    arg0->z += sp10[2];
    signs ^= (arg0->x - arg1->x) & 0x80000000;
    signs ^= ((arg0->z - arg1->z) & 0x80000000) >> 1;
    if (signs != 0) {
        arg0->x = arg1->x;
        arg0->z = arg1->z;
        return 1;
    }
    return 0;
}
