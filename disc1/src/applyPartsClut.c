typedef struct {
    short x;
    short y;
    short w;
    short h;
} RECT;

typedef struct {
    unsigned char pad0;
    unsigned char Cc_cnt;
    unsigned char Cc_wait;
    unsigned char Cc_num;
    unsigned short Cc_pos_x;
    unsigned short Cc_pos_y;
    unsigned char pad8[0x30];
    RECT clutRect[2];
    void *pModel;
} CC_PARTS_WORK;

typedef struct {
    unsigned char pad[0x14];
    int pTmd;
    int pPacket;
    int pTmd2;
    int pPacket2;
} OBJ_MODEL_WORK;

typedef struct {
    unsigned char pad[0x14];
    unsigned int nPoly;
} TMD_MEM;

unsigned short getClut(int, int);

/**
 * Applies one CLUT row to a character part. It looks up the CLUT for row
 * clutRow, rewrites the CLUT halfword of every polygon packet in both TMD
 * models of the part, then records the CLUT's row in the part's two 16x1
 * rectangles.
 */
void applyPartsClut(unsigned int clutRow, CC_PARTS_WORK *parts) {
    unsigned int polyCount;
    unsigned int clut;
    unsigned int i;
    unsigned int clutY;
    unsigned int *packet;
    unsigned int *packetBase;
    OBJ_MODEL_WORK *model;
    RECT *rect;

    model = (OBJ_MODEL_WORK *) parts->pModel;
    clut = getClut(0x130, clutRow + 0x1E0);
    polyCount = ((TMD_MEM *) model->pTmd)->nPoly;
    packetBase = (unsigned int *) model->pPacket;
    packet = packetBase;
    if (polyCount) {
        clutY = packetBase[3] >> 22;
    }
    for (i = 0; i < polyCount * 2; i++) {
        packet[3] = (packet[3] & 0xFFFF) | (clut << 16);
        packet += 10;
    }
    polyCount = ((TMD_MEM *) model->pTmd2)->nPoly;
    packetBase = (unsigned int *) model->pPacket2;
    packet = packetBase;
    if (polyCount) {
        clutY = packetBase[3] >> 22;
    }
    for (i = 0; i < polyCount * 2; i++) {
        packet[3] = (packet[3] & 0xFFFF) | (clut << 16);
        packet += 13;
    }
    for (i = 0; i < 2; i++) {
        rect = &parts->clutRect[i];
        rect->y = (short) clutY;
        rect->w = 0x10;
        rect->h = 1;
    }
}
