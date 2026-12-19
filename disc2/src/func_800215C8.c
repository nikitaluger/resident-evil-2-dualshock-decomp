/* identical to func_800215C8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct { s32 vx, vy, vz; } VECTOR;
typedef struct { u8 b[8]; } ATTACK_WORK;
typedef struct { ATTACK_WORK Tbl[2]; } ATTACK_WORK_PAIR;

typedef struct {
    u8 Routine0;    /* 0x00 */
    u8 Routine1;    /* 0x01 */
    u8 Free0;       /* 0x02 */
    u8 Free1;       /* 0x03 */
    u16 Transx;     /* 0x04 */
    u16 Transy;     /* 0x06 */
    s8 Add_x;       /* 0x08 */
    s8 Add_y;       /* 0x09 */
    s8 Add_z;       /* 0x0A */
    u8 Free2;       /* 0x0B */
    s16 Speed_x;    /* 0x0C */
    s16 Speed_y;    /* 0x0E */
    s16 Speed_z;    /* 0x10 */
    u16 Free3;      /* 0x12 */
    u16 Free4;      /* 0x14 */
    u16 Free5;      /* 0x16 */
    u16 Be_flg;     /* 0x18 */
    u8 Wk_no;       /* 0x1A */
    s8 Padd0;       /* 0x1B */
    u8 Id;          /* 0x1C */
    u8 Id2;         /* 0x1D */
    u8 Type;        /* 0x1E */
    u8 Mov_cnt;     /* 0x1F */
    u8 Anm_time;    /* 0x20 */
    u8 Anm_cnt;     /* 0x21 */
    s16 DirY;       /* 0x22 */
    s16 Mov_x;      /* 0x24 */
    s16 Mov_y;      /* 0x26 */
    u8 pad28[0x34 - 0x28];
    s16 Pos_x;      /* 0x34 */
    s16 Pos_y;      /* 0x36 */
    s16 Pos_z;      /* 0x38 */
} ESP_WORK;

extern u8 D_8001093C[];
extern u8 D_8009DB00[];
extern ESP_WORK *D_800DCB88;

s32 func_8001CBE8(u32 arg0, s16 arg1, void *arg2, void *arg3);
s32 func_80047098(VECTOR *arg0, s16 arg1, void *arg2, s32 arg3);
void func_8005BA00(u32 arg0, void *arg1);

void func_800215C8(void) {
    VECTOR tvec;
    ATTACK_WORK_PAIR Aw;

    Aw = *(ATTACK_WORK_PAIR *)D_8001093C;
    tvec.vx = D_800DCB88->Pos_x;
    tvec.vy = D_800DCB88->Pos_y;
    tvec.vz = D_800DCB88->Pos_z;
    switch (D_800DCB88->Free3) {
    case 0:
        D_800DCB88->Free3 = 1;
        D_800DCB88->Be_flg = 0x8403;
        D_800DCB88->Routine0 = 0;
        D_800DCB88->Routine1 = 0x31;
        func_8005BA00(0x01130001, &tvec);
        if (!(D_800DCB88->Be_flg & 0x80)) {
            func_80047098(&tvec, D_800DCB88->DirY, &Aw.Tbl[0], 0x1002000B);
            tvec.vy += 1800;
            func_80047098(&tvec, D_800DCB88->DirY, &Aw.Tbl[0], 0x1002000B);
        } else {
            func_80047098(&tvec, D_800DCB88->DirY, &Aw.Tbl[1], 0x1002000B);
            tvec.vy += 1800;
            func_80047098(&tvec, D_800DCB88->DirY, &Aw.Tbl[1], 0x1002000B);
        }
        if (D_800DCB88->Free2 == 0xFF) {
            D_800DCB88->Pos_y -= 470;
            D_800DCB88->Speed_x = 0;
            D_800DCB88->Speed_y = 240;
            D_800DCB88->Add_x = 0;
            D_800DCB88->Add_y = 0;
        } else {
            D_800DCB88->Speed_x = 0;
            D_800DCB88->Speed_y = 240;
            D_800DCB88->Add_x = -23;
            D_800DCB88->Add_y = 0;
        }
        func_8001CBE8(0x030F2000, D_800DCB88->DirY, &D_8009DB00, &D_800DCB88->Pos_x);
        func_8001CBE8(0x040C2000, D_800DCB88->DirY, &D_8009DB00, &D_800DCB88->Pos_x);
        func_8001CBE8(0x041D1800, D_800DCB88->DirY, &D_8009DB00, &D_800DCB88->Pos_x);
        break;
    case 1:
        D_800DCB88->Free3 = 2;
        if (D_800DCB88->Free2 == 0xFF) {
            D_800DCB88->Pos_y -= 600;
        }
        func_8001CBE8(0x031F2000, D_800DCB88->DirY, &D_8009DB00, &D_800DCB88->Pos_x);
        if (D_800DCB88->Free2 == 0xFF) {
            D_800DCB88->Pos_y -= 470;
        }
        break;
    case 2:
        D_800DCB88->Free3 = 3;
        if (D_800DCB88->Free2 == 0xFF) {
            D_800DCB88->Pos_y -= 600;
        }
        func_8001CBE8(0x03142000, D_800DCB88->DirY, &D_8009DB00, &D_800DCB88->Pos_x);
        break;
    case 3:
        D_800DCB88->Free3 = 4;
        if (D_800DCB88->Free2 == 0xFF) {
            D_800DCB88->Pos_y -= 600;
        }
        func_8001CBE8(0x040D2800, D_800DCB88->DirY, &D_8009DB00, &D_800DCB88->Pos_x);
        break;
    case 4:
        if (D_800DCB88->Free2 == 0xFF) {
            D_800DCB88->Pos_y -= 600;
        }
        func_8001CBE8(0x030F2000, D_800DCB88->DirY, &D_8009DB00, &D_800DCB88->Pos_x);
        D_800DCB88->Be_flg = (D_800DCB88->Routine0 = (D_800DCB88->Routine1 = 0));
        break;
    }
}
