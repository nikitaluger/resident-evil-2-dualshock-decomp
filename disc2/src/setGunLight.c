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
extern s32 gPlayerPosZ;
extern s16 gPlayerCdirY;
extern s16 gViewIndex;
extern u8 gGunLightState[2];
extern u8 gGunLightFlashColorGB[2];
extern u8 gGunLightViewBackup[];
extern s32 gGunLightPosX;
extern s32 gGunLightPosY;
extern s32 gGunLightPosZ;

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
    memCopyBytes(&gGunLightViewBackup[0], view, 0x28);
    view[3] = 0;
    *(s16 *)(view + 0x26) = 1;
    lightOfs = (LightOffset *)0x1F80002C;
    lightOfs->x = 0x4B0;
    lightOfs->z = 0;
    rotateVectorByDir(gPlayerCdirY, (s32 *)lightOfs, (s32 *)lightOfs);
    gGunLightPosY = -0x960;
    gGunLightState[1] = 0xFF;
    gGunLightFlashColorGB[0] = 0xE6;
    gGunLightFlashColorGB[1] = 0xA0;
    gGunLightPosX = doorSoundPos + lightOfs->x;
    gGunLightPosZ = gPlayerPosZ + lightOfs->z;
    switch (gGunLightState[0])
    {
    case 0:
    {
        s32 cmp;
        u32 val;
        if (view[0xA] < 0xFFU) {
            view[0xA] = 0xFF;
        }
        if (view[0xB] < gGunLightFlashColorGB[0]) {
            view[0xB] = gGunLightFlashColorGB[0];
        }
        val = gGunLightFlashColorGB[1];
        cmp = view[0xC] < val;
        if (cmp != 0) {
            view[0xC] = (u8)val;
        }
        gGunLightState[0] += 1;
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
        val = gGunLightFlashColorGB[0] >> 1;
        if (view[0xB] < val) {
            view[0xB] = (u8)val;
        }
        val = gGunLightFlashColorGB[1] >> 1;
        cmp = view[0xC] < val;
        if (cmp != 0) {
            view[0xC] = (u8)val;
        }
        gGunLightState[0] += 1;
        break;
    }

}
    *(s16 *)(view + 0x1C) = (s16)gGunLightPosX;
    *(s16 *)(view + 0x1E) = (s16)gGunLightPosY;
    *(s16 *)(view + 0x20) = (s16)gGunLightPosZ;
    *(s16 *)(view + 0x26) = 0x1770;
}
