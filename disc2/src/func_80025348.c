/* identical to func_80025348 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char Routine0;
    unsigned char Routine1;
    unsigned char pad2[0x16];
    unsigned short Be_flg;
    unsigned char pad1A[0x1A];
    short Pos_x;
    unsigned char pad36[4];
    unsigned short Mag;
} ESP_WORK;

extern ESP_WORK *D_800DCB88;
extern unsigned char D_8009DB00;

int func_8001CBE8(int, int, void *, void *);

void func_80025348(void) {
    ESP_WORK *self;

    self = D_800DCB88;
    self->Routine1 = 0;
    self->Routine0 = 0;
    self->Be_flg = 0;
    func_8001CBE8(0x14000000 | D_800DCB88->Mag, 0, (void *) &D_8009DB00, (void *) &D_800DCB88->Pos_x);
}
