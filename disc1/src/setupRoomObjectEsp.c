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
extern u8 *pRoom;
extern struct OBJ_MODEL_WORK gRoomObjects[];
void espCall(s32 arg0, s32 arg1, u8 *arg2, s16 *arg3);

void setupRoomObjectEsp(void) {
    u32 Cnt;
    u32 i;
    u32 D0;
    struct SVECTOR Svec;
    struct OBJ_MODEL_WORK *pOm;

    Cnt = pRoom[2];
    for (i = 0; i < Cnt;) {
        pOm = &gRoomObjects[i++];
        if ((pOm->Be_flg & 1) == 0) {
            continue;
        }
        D0 = pOm->Free0;
        if ((pOm->Free0 & 0x80) == 0) {
            continue;
        }
        D0 = (D0 & 0x60) >> 5;
        Svec.vx = 0;
        Svec.vy = -90;
        Svec.vz = 0;
        if (D0 == 0) {
            D0 = 1;
        }
        espCall(((D0 * 8) + 7) << 0x10 | 0x05002800, 0, pOm->M, (s16 *)&Svec);
    }
}
