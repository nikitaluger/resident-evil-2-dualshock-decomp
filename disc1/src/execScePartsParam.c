typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
    unsigned char pad2[0x134];
    void *pWork;
} SCE_TASK;

typedef struct {
    unsigned int Be_flg;
    unsigned char pad4[0x6C];
    unsigned int Poly_rgb;
    unsigned char pad74[0x24];
    short Free[7];
    unsigned char padA6[6];
} PARTS_W;

typedef struct {
    unsigned char pad0[2];
    unsigned char Ptr;
    unsigned char Poly_R;
    unsigned char Poly_G;
    unsigned char Poly_B;
    unsigned short Free0;
    unsigned short Free2;
    unsigned short Free6;
    unsigned short Free1;
    unsigned short Free3;
} SCE_PARTS_BOMB;

typedef struct {
    unsigned char pad[0x198];
    PARTS_W *pSin_parts_ptr;
} WORK;

/**
 * SCD parts-parameter opcode handler: applies a scripted colour and free-word
 * update to one of the actor's parts (selected by the Ptr byte), setting the
 * Be_flg bits 0x4A, packing Poly_R/G/B into Poly_rgb, clearing Free[4] and
 * copying five free words, then advancing the script pointer by 0x10. Always
 * returns 1.
 */
int execScePartsParam(SCE_TASK *pSce) {
    SCE_PARTS_BOMB *pParam;
    PARTS_W *pParts;
    unsigned int Rgb;

    pParam = (SCE_PARTS_BOMB *) pSce->Data;
    pParts = ((WORK *) pSce->pWork)->pSin_parts_ptr + pParam->Ptr;
    pParts->Be_flg |= 0x4A;
    Rgb = pParam->Poly_R;
    Rgb |= (unsigned int) pParam->Poly_G << 8;
    Rgb |= (unsigned int) pParam->Poly_B << 16;
    pParts->Free[4] = 0;
    pParts->Poly_rgb = Rgb;
    pParts->Free[0] = pParam->Free0;
    pParts->Free[2] = pParam->Free2;
    pParts->Free[6] = pParam->Free6;
    pParts->Free[1] = pParam->Free1;
    pParts->Free[3] = pParam->Free3;
    pSce->Data += 0x10;
    return 1;
}
