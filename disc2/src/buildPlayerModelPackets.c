/* identical to buildPlayerModelPackets in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    u32 Be_flg;
    u32 Attribute;
    u32 *pTmd;
    u32 *pPacket;
    u32 *pTmd2;
    u32 *pPacket2;
    u8 pad[0xAC - 0x18];
} PARTS_W;

typedef struct {
    u8 pad0[8];
    u8 Id;
    u8 pad1[0x14 - 9];
    u32 *pTmd;
    u8 pad2[0x104 - 0x18];
    u8 Tpage;
    u8 Clut;
    u8 nFloor;
    u8 Parts_num;
    u8 pad3[0x198 - 0x108];
    PARTS_W *pSin_parts_ptr;
} PLAYER_WORK;

typedef struct {
    u32 Common_flg[8];
} SAVE_DATA_ST;

typedef struct {
    PLAYER_WORK Player;
    u8 pad[0x4C5C - 0x19C];
    SAVE_DATA_ST SaveData;
} GSt;

extern GSt gPlayerWork;
#define G gPlayerWork
extern u32 *D_800D77F8;
extern u32 *D_800D8CA4;
extern u32 *D_800D7618;
extern u32 *D_800D7810;

void buildGt3Packets(void *a, u32 *b, u32 c);
void buildGt4Packets(void *a, u32 *b, u32 c);
u32 checkBitFlag(u32 *a, u32 b);
void textureMoveAll(void *a, u32 b, u32 c, s32 d);

/* Builds GT3/GT4 rendering packets for all player model parts, with special TMD replacement for part 11 and texture scrolling for Leon/Claire when a save flag is set. */ void buildPlayerModelPackets(void) {
    PARTS_W *pParts;
    PARTS_W *pPartsSave;
    PARTS_W *pPartsRestore;
    u32 *Save_tmd;
    u32 *Save_tmd2;
    u32 *Save_pac;
    u32 *Save_pac2;
    PLAYER_WORK *pPl;
    s32 Parts_num;

    pPl = &G.Player;
    Parts_num = G.Player.Parts_num;
    if (G.Player.pTmd != 0) {
        pPartsSave = G.Player.pSin_parts_ptr;
        Save_tmd = pPartsSave[11].pTmd;
        Save_tmd2 = pPartsSave[11].pTmd2;
        Save_pac = pPartsSave[11].pPacket;
        Save_pac2 = pPartsSave[11].pPacket2;
        pPartsSave[11].pTmd = D_800D77F8;
        pPartsSave[11].pTmd2 = D_800D8CA4;
        pPartsSave[11].pPacket = D_800D7618;
        pPartsSave[11].pPacket2 = D_800D7810;
        pParts = G.Player.pSin_parts_ptr;
        while (Parts_num-- != 0) {
            buildGt3Packets((void *)&pParts->Attribute, pParts->pPacket, 1);
            buildGt4Packets((void *)&pParts->Attribute, pParts->pPacket2, 1);
            pParts++;
        }
        pPartsRestore = G.Player.pSin_parts_ptr;
        pPartsRestore[11].pTmd = Save_tmd;
        pPartsRestore[11].pTmd2 = Save_tmd2;
        pPartsRestore[11].pPacket = Save_pac;
        pPartsRestore[11].pPacket2 = Save_pac2;
        if ((pPl->Id == 0 || pPl->Id == 2) && checkBitFlag(G.SaveData.Common_flg, 0x3E) != 0) {
            pParts = pPl->pSin_parts_ptr;
            textureMoveAll((void *)&pParts->Attribute, pPl->Tpage + 2, 0, pPl->Clut + 0x1E2);
        }
    }
}
