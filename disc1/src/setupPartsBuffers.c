/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s32 gTmdCopyBuffer;
extern s32 gPartsTmd;
extern s32 gPartsTmd2;
extern s32 gPacketBuffer;
extern s32 gPartsPacket;
extern s32 gPartsPacket2;

typedef struct {
    char pad0[0x1A4];
    void *m1A4;
} Rec_func_8002E4F8_arg0;
typedef struct {
    char pad0[0x76C];
    s32 m76C;
    s32 m770;
    s32 m774;
    s32 m778;
} Rec_func_8002E4F8_temp_v0;

/* Copies the player parts work TMD/packet pointers into globals and advances the rodem buffer pointer by 0x5200. */ s32 setupPartsBuffers(void *pPlayer, s32 gRodemBufPtr) {
    void *pParts;

    pParts = (((Rec_func_8002E4F8_arg0 *) pPlayer)->m1A4);
    gTmdCopyBuffer = gRodemBufPtr;
    gRodemBufPtr += 0x3000;
    gPacketBuffer = gRodemBufPtr;
    gPartsTmd = (((Rec_func_8002E4F8_temp_v0 *) pParts)->m76C);
    gPartsPacket = (((Rec_func_8002E4F8_temp_v0 *) pParts)->m770);
    gPartsTmd2 = (((Rec_func_8002E4F8_temp_v0 *) pParts)->m774);
    gPartsPacket2 = (((Rec_func_8002E4F8_temp_v0 *) pParts)->m778);
    return gRodemBufPtr + 0x2200;
}



