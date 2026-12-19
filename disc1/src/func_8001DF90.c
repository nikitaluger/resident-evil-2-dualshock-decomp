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

extern ESP_WORK *gEspCurrent;
extern s32 gScaCollisionFlags;
extern void (*gEspRoutines[])(void *);
extern unsigned char GsIDMATRIX[];

extern s32 espSpawn(s32, s32, void *, void *);
extern s32 scaCheckFloor(s32 *, s32, s32, s32);
extern s32 scaCheckWaterHeight(short, short);

void func_8001DF90(void) {
    s32 sp10[3];
    s32 temp_v0;
    ESP_WORK *p;
    ESP_WORK * p_own;
    ESP_WORK *q;
    s32 idx;

    temp_v0 = scaCheckWaterHeight(gEspCurrent->Pos_x, gEspCurrent->Pos_z);
    if ((temp_v0 != 0) && (temp_v0 < gEspCurrent->Pos_y)) {
        espSpawn(gEspCurrent->unk3A | 0x1A010000, 0, &GsIDMATRIX, &gEspCurrent->Pos_x);
        p_own = gEspCurrent;
        p_own->Routine1 = 0;
        p_own->Routine0 = 0;
        q = gEspCurrent;
        p_own->unk18 = 0;
        if (q->unk1C == 0x1D) {
            gEspRoutines[q->unk02](q);
        }
        return;
    }

    sp10[0] = gEspCurrent->Pos_x;
    sp10[1] = gEspCurrent->Pos_y;
    sp10[2] = gEspCurrent->Pos_z;
    temp_v0 = scaCheckFloor(sp10, 2, 0x2000, 0);
    if (temp_v0 < sp10[1]) {
        gEspRoutines[gEspCurrent->unk02]((void *)temp_v0);
        return;
    }
    if (gScaCollisionFlags != 0) {
        p = gEspCurrent;
        if ((void *)temp_v0 != p->unk14) {
            idx = p->unk02;
        } else {
            idx = p->unk03;
        }
        gEspRoutines[idx]((void *)temp_v0);
        return;
    }
    gEspCurrent->unk14 = (unsigned char *)temp_v0;
}
