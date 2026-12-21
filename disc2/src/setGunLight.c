/* cleaned from m2c draft */
#ifndef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#endif

typedef struct {
    s16 x;
    s16 pad;
    s16 z;
} LightOffset; /* 2D offset rotated into world space; z sits at +4 */

void memCopyBytes(u8 *arg0, u8 *arg1, s32 arg2); /* matched callee */
void rotateVectorByDir(s16 dir, s32 *p, s32 *q);       /* extern */
extern void *gRoomWork;
extern s32 doorSoundPos;
extern s32 D_800CFBF0;
extern s16 gPlayerCdirY;
extern s16 gViewIndex;
extern u8 D_800DF302[2];
extern u8 D_800DF304[2];
extern u8 D_800DF308[];
extern s32 D_800DF330;
extern s32 D_800DF334;
extern s32 D_800DF338;

/**
 * Sets up the gun muzzle-flash light for the current view: saves the view
 * record, places the light 1200 units ahead of the player (offset rotated by
 * the player's facing), and ramps its colour from full to half over two
 * frames.  Finally it stores the light position and height in the record.
 */
void setGunLight(void) {
    s32 unused0;
    u32 unused1;
    u8 *view;
    LightOffset *lightOfs;

    view = (u8 *)M2C_FIELD(gRoomWork, s32 *, 0x2C) + (gViewIndex * 0x28);
    memCopyBytes(&D_800DF308[0], view, 0x28);
    view[3] = 0;
    *(s16 *)(view + 0x26) = 1;
    lightOfs = (LightOffset *)0x1F80002C;
    lightOfs->x = 0x4B0;
    lightOfs->z = 0;
    rotateVectorByDir(gPlayerCdirY, (s32 *)lightOfs, (s32 *)lightOfs);
    D_800DF334 = -0x960;
    D_800DF302[1] = 0xFF;
    D_800DF304[0] = 0xE6;
    D_800DF304[1] = 0xA0;
    D_800DF330 = doorSoundPos + lightOfs->x;
    D_800DF338 = D_800CFBF0 + lightOfs->z;
    switch (D_800DF302[0])
    {
    case 0:
    {
        s32 cmp;
        u32 val;
        if (view[0xA] < 0xFFU) {
            view[0xA] = 0xFF;
        }
        if (view[0xB] < D_800DF304[0]) {
            view[0xB] = D_800DF304[0];
        }
        val = D_800DF304[1];
        cmp = view[0xC] < val;
        if (cmp != 0) {
            view[0xC] = (u8)val;
        }
        D_800DF302[0] += 1;
        break;
    }

    case 1:
    {
        s32 cmp;
        u32 val;
        u8 half = 0x7F;
        if (view[0xA] < half) {
            view[0xA] = half;
        }
        val = D_800DF304[0] >> 1;
        if (view[0xB] < val) {
            view[0xB] = (u8)val;
        }
        val = D_800DF304[1] >> 1;
        cmp = view[0xC] < val;
        if (cmp != 0) {
            view[0xC] = (u8)val;
        }
        D_800DF302[0] += 1;
        break;
    }

}
    *(s16 *)(view + 0x1C) = (s16)D_800DF330;
    *(s16 *)(view + 0x1E) = (s16)D_800DF334;
    *(s16 *)(view + 0x20) = (s16)D_800DF338;
    *(s16 *)(view + 0x26) = 0x1770;
}
