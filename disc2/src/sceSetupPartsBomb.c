/* identical to func_80058F78 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
 * SCE command that configures a model part's bomb effect parameters (color and free values) from
 * script data and advances the script pointer.
 */
int sceSetupPartsBomb(SCE_TASK *pSce) {
    SCE_PARTS_BOMB *pData;
    PARTS_W *pP_ptr;
    unsigned int Rgb;

    pData = (SCE_PARTS_BOMB *) pSce->Data;
    pP_ptr = ((WORK *) pSce->pWork)->pSin_parts_ptr + pData->Ptr;
    pP_ptr->Be_flg |= 0x4A;
    Rgb = pData->Poly_R;
    Rgb |= (unsigned int) pData->Poly_G << 8;
    Rgb |= (unsigned int) pData->Poly_B << 16;
    pP_ptr->Free[4] = 0;
    pP_ptr->Poly_rgb = Rgb;
    pP_ptr->Free[0] = pData->Free0;
    pP_ptr->Free[2] = pData->Free2;
    pP_ptr->Free[6] = pData->Free6;
    pP_ptr->Free[1] = pData->Free1;
    pP_ptr->Free[3] = pData->Free3;
    pSce->Data += 0x10;
    return 1;
}
