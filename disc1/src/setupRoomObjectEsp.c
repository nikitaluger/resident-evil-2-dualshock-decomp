struct OBJ_MODEL_WORK {
    s32 Be_flg;
    u8 pad0[0x20];
    u8 M[0x121];
    u8 Free0;
    u8 pad1[0xB2];
};
struct SVECTOR {
    s16 vx;
    s16 vy;
    s16 vz;
};
extern u8 *gCurrentRoom;
extern struct OBJ_MODEL_WORK gRoomObjects[];
void espCall(s32 arg0, s32 arg1, u8 *arg2, s16 *arg3);

/**
 * Walks the room's object models and starts an ESP effect for every active
 * object that asks for one: the effect subtype comes from bits 5-6 of Free0
 * (0 meaning 1) and the effect is placed at the object's matrix with a
 * downward (0, -90, 0) offset.
 */
void setupRoomObjectEsp(void) {
    u32 count;
    u32 i;
    u32 espType;
    struct SVECTOR offsetVec;
    struct OBJ_MODEL_WORK *pObj;

    count = gCurrentRoom[2];
    for (i = 0; i < count;) {
        pObj = &gRoomObjects[i++];
        if ((pObj->Be_flg & 1) == 0) {
            continue;
        }
        espType = pObj->Free0;
        if ((pObj->Free0 & 0x80) == 0) {
            continue;
        }
        espType = (espType & 0x60) >> 5;
        offsetVec.vx = 0;
        offsetVec.vy = -90;
        offsetVec.vz = 0;
        if (espType == 0) {
            espType = 1;
        }
        espCall(((espType * 8) + 7) << 0x10 | 0x05002800, 0, pObj->M, (s16 *)&offsetVec);
    }
}
