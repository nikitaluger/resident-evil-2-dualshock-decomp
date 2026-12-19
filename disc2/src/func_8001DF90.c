/* identical to func_8001DF90 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char Routine0;
    unsigned char Routine1;
    unsigned char unk02;
    unsigned char unk03;
    unsigned char pad04[0x10];
    unsigned char *unk14;
    short unk18;
    unsigned char pad1A[2];
    unsigned char unk1C;
    unsigned char pad1D[0x17];
    short Pos_x;
    short Pos_y;
    short Pos_z;
    unsigned short unk3A;
} ESP_WORK;

extern ESP_WORK *D_800DCB88;
extern s32 D_800DCB80;
extern void (*D_8009D824[])(void *);
extern unsigned char D_8009DB00[];

extern s32 func_8001CBE8(s32, s32, void *, void *);
extern s32 func_8004FB78(s32 *, s32, s32, s32);
extern s32 func_8005278C(short, short);

void func_8001DF90(void) {
    s32 sp10[3];
    s32 temp_v0;
    ESP_WORK *p;
    ESP_WORK * p_own;
    ESP_WORK *q;
    s32 idx;

    temp_v0 = func_8005278C(D_800DCB88->Pos_x, D_800DCB88->Pos_z);
    if ((temp_v0 != 0) && (temp_v0 < D_800DCB88->Pos_y)) {
        func_8001CBE8(D_800DCB88->unk3A | 0x1A010000, 0, &D_8009DB00, &D_800DCB88->Pos_x);
        p_own = D_800DCB88;
        p_own->Routine1 = 0;
        p_own->Routine0 = 0;
        q = D_800DCB88;
        p_own->unk18 = 0;
        if (q->unk1C == 0x1D) {
            D_8009D824[q->unk02](q);
        }
        return;
    }

    sp10[0] = D_800DCB88->Pos_x;
    sp10[1] = D_800DCB88->Pos_y;
    sp10[2] = D_800DCB88->Pos_z;
    temp_v0 = func_8004FB78(sp10, 2, 0x2000, 0);
    if (temp_v0 < sp10[1]) {
        D_8009D824[D_800DCB88->unk02]((void *)temp_v0);
        return;
    }
    if (D_800DCB80 != 0) {
        p = D_800DCB88;
        if ((void *)temp_v0 != p->unk14) {
            idx = p->unk02;
        } else {
            idx = p->unk03;
        }
        D_8009D824[idx]((void *)temp_v0);
        return;
    }
    D_800DCB88->unk14 = (unsigned char *)temp_v0;
}
