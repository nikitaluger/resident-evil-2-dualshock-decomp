/* identical to func_8001F6E0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    u8 Be_flg;
    u8 pad01;
    u8 Free0;
    u8 Free1;
    u8 pad04[4];
    s8 Add_x;
    s8 Add_y;
    s8 Add_z;
    u8 pad0B;
    s16 Speed_x;
    s16 Speed_y;
    s16 Speed_z;
    u8 pad12[2];
    s32 Free4;
    s16 Routine0;
    u8 pad1A[8];
    s16 DirY;
    s16 Mov_x;
    s16 Mov_y;
    s16 Mov_z;
    u8 pad2A[0x34 - 0x2A];
    s16 Pos_x;
    s16 Pos_y;
    s16 Pos_z;
} ESP_WORK;

typedef struct {
    s32 vx;
    s32 vy;
    s32 vz;
} VECTOR;

typedef struct {
    u32 a;
    u32 b;
} ATTACK_WORK;

typedef void (*ESP_FN)(void);

extern ESP_WORK *D_800DCB88;
extern u8 D_80010908[];
extern ESP_FN D_8009D824[];
extern s32 D_800CFB40;
extern s32 D_800CFB44;
extern s32 D_800CFB48;
extern s32 D_800DCB80;

s32 func_80047098(VECTOR *v, s16 dir, ATTACK_WORK *pAw, s32 flg);
s32 func_8004FB78(VECTOR *v, s32 a, s32 b, s32 c);
void func_8001D894(void);

void func_8001F6E0(void) {
    VECTOR tvec;
    u32 Aw[2];
    ESP_WORK *pEsp;
    ESP_WORK *pEsp2;

    __builtin_memcpy(Aw, D_80010908, 8);

    pEsp = D_800DCB88;
    if (pEsp->Pos_x > 32000 || pEsp->Pos_z > 32000) {
        pEsp->Be_flg = 0;
        pEsp->Routine0 = 0;
    }
    pEsp2 = D_800DCB88;
    if (pEsp2->Pos_x < -32000 || pEsp2->Pos_z < -32000) {
        pEsp2->Be_flg = 0;
        pEsp2->Routine0 = 0;
    }

    tvec.vx = D_800DCB88->Pos_x;
    tvec.vy = D_800DCB88->Pos_y;
    tvec.vz = D_800DCB88->Pos_z;

    if (func_80047098(&tvec, D_800DCB88->DirY, (ATTACK_WORK *)Aw, 0x30011) != 0) {
        ((VECTOR *)&D_800CFB40)->vx = D_800DCB88->Pos_x;
        ((VECTOR *)&D_800CFB40)->vy = D_800DCB88->Pos_y;
        ((VECTOR *)&D_800CFB40)->vz = D_800DCB88->Pos_z;
        D_8009D824[D_800DCB88->Free0]();
    } else {
        tvec.vy = func_8004FB78(&tvec, 2, 0x2000, 0);
        D_800DCB88->Free4 = tvec.vy - 10;
        if (func_80047098(&tvec, D_800DCB88->DirY, (ATTACK_WORK *)Aw, 0x20011) != 0) {
            D_8009D824[D_800DCB88->Free0]();
        } else {
            if (D_800DCB80 == 0) {
                return;
            }
            D_800DCB88->Speed_x -= (s8)D_800DCB88->Add_x;
            D_800DCB88->Speed_y -= (s8)D_800DCB88->Add_y;
            D_800DCB88->Speed_z -= (s8)D_800DCB88->Add_z;
            D_800DCB88->Mov_x -= D_800DCB88->Speed_x;
            D_800DCB88->Mov_y -= D_800DCB88->Speed_y;
            D_800DCB88->Mov_z -= D_800DCB88->Speed_z;
            D_800DCB88->Speed_x -= (s8)D_800DCB88->Add_x;
            D_800DCB88->Speed_y -= (s8)D_800DCB88->Add_y;
            D_800DCB88->Speed_z -= (s8)D_800DCB88->Add_z;
            D_800DCB88->Mov_x -= D_800DCB88->Speed_x / 3;
            D_800DCB88->Mov_y -= D_800DCB88->Speed_y / 3;
            D_800DCB88->Mov_z -= D_800DCB88->Speed_z / 3;
            func_8001D894();
            D_8009D824[D_800DCB88->Free1]();
        }
    }
}
