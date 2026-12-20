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
extern u32 *gAltPartsTmd;
extern u32 *gAltPartsTmd2;
extern u32 *gAltPartsPacket;
extern u32 *gAltPartsPacket2;

void buildModelGt3Primitives(void *a, u32 *b, u32 c);
void PresetObjectGT4_neo(void *a, u32 *b, u32 c);
u32 Check_event_flg(u32 *a, u32 b);
void Texture_Move(void *a, u32 b, u32 c, s32 d);

/**
 * Rebuilds the draw packets of all player model parts and retargets their textures. It temporarily
 * swaps part 11's TMD/packet pointers for the alternate buffers, re-emits the GT3/GT4 packets for
 * every part, restores part 11, and, for a player with Id 0 or 2 when event flag 0x3E is set, moves
 * the textures to the player's current page and CLUT.
 */
void Pl_set_packet(void) {
    PARTS_W *pParts;
    PARTS_W *pPartsSaved;
    PARTS_W *pPartsRestore;
    u32 *Save_tmd;
    u32 *Save_tmd2;
    u32 *Save_pac;
    u32 *Save_pac2;
    PLAYER_WORK *pPlayer;
    s32 Parts_num;

    pPlayer = &G.Player;
    Parts_num = G.Player.Parts_num;
    if (G.Player.pTmd != 0) {
        pPartsSaved = G.Player.pSin_parts_ptr;
        Save_tmd = pPartsSaved[11].pTmd;
        Save_tmd2 = pPartsSaved[11].pTmd2;
        Save_pac = pPartsSaved[11].pPacket;
        Save_pac2 = pPartsSaved[11].pPacket2;
        pPartsSaved[11].pTmd = gAltPartsTmd;
        pPartsSaved[11].pTmd2 = gAltPartsTmd2;
        pPartsSaved[11].pPacket = gAltPartsPacket;
        pPartsSaved[11].pPacket2 = gAltPartsPacket2;
        pParts = G.Player.pSin_parts_ptr;
        while (Parts_num-- != 0) {
            buildModelGt3Primitives((void *)&pParts->Attribute, pParts->pPacket, 1);
            PresetObjectGT4_neo((void *)&pParts->Attribute, pParts->pPacket2, 1);
            pParts++;
        }
        pPartsRestore = G.Player.pSin_parts_ptr;
        pPartsRestore[11].pTmd = Save_tmd;
        pPartsRestore[11].pTmd2 = Save_tmd2;
        pPartsRestore[11].pPacket = Save_pac;
        pPartsRestore[11].pPacket2 = Save_pac2;
        if ((pPlayer->Id == 0 || pPlayer->Id == 2) && Check_event_flg(G.SaveData.Common_flg, 0x3E) != 0) {
            pParts = pPlayer->pSin_parts_ptr;
            Texture_Move((void *)&pParts->Attribute, pPlayer->Tpage + 2, 0, pPlayer->Clut + 0x1E2);
        }
    }
}
