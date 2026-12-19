/* identical to func_80029C94 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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

extern GSt D_800CFBB0;
#define G D_800CFBB0
extern u32 *D_800D77F8;
extern u32 *D_800D8CA4;
extern u32 *D_800D7618;
extern u32 *D_800D7810;

void func_8002CBE0(void *a, u32 *b, u32 c);
void func_8002CD40(void *a, u32 *b, u32 c);
u32 func_80077318(u32 *a, u32 b);
void func_80017054(void *a, u32 b, u32 c, s32 d);

void func_80029C94(void) {
    PARTS_W *pP_ptr;
    PARTS_W *pP_save;
    PARTS_W *pP_restore;
    u32 *Save_tmd;
    u32 *Save_tmd2;
    u32 *Save_pac;
    u32 *Save_pac2;
    PLAYER_WORK *pPl;
    s32 Parts_num;

    pPl = &G.Player;
    Parts_num = G.Player.Parts_num;
    if (G.Player.pTmd != 0) {
        pP_save = G.Player.pSin_parts_ptr;
        Save_tmd = pP_save[11].pTmd;
        Save_tmd2 = pP_save[11].pTmd2;
        Save_pac = pP_save[11].pPacket;
        Save_pac2 = pP_save[11].pPacket2;
        pP_save[11].pTmd = D_800D77F8;
        pP_save[11].pTmd2 = D_800D8CA4;
        pP_save[11].pPacket = D_800D7618;
        pP_save[11].pPacket2 = D_800D7810;
        pP_ptr = G.Player.pSin_parts_ptr;
        while (Parts_num-- != 0) {
            func_8002CBE0((void *)&pP_ptr->Attribute, pP_ptr->pPacket, 1);
            func_8002CD40((void *)&pP_ptr->Attribute, pP_ptr->pPacket2, 1);
            pP_ptr++;
        }
        pP_restore = G.Player.pSin_parts_ptr;
        pP_restore[11].pTmd = Save_tmd;
        pP_restore[11].pTmd2 = Save_tmd2;
        pP_restore[11].pPacket = Save_pac;
        pP_restore[11].pPacket2 = Save_pac2;
        if ((pPl->Id == 0 || pPl->Id == 2) && func_80077318(G.SaveData.Common_flg, 0x3E) != 0) {
            pP_ptr = pPl->pSin_parts_ptr;
            func_80017054((void *)&pP_ptr->Attribute, pPl->Tpage + 2, 0, pPl->Clut + 0x1E2);
        }
    }
}
