/* identical to func_8001F530 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char flg0;
    unsigned char pad1[0x17];
    short be18;
    unsigned char pad1A[0x1A];
    short x34;
    short x36;
    short x38;
} ESP_WORK;

extern ESP_WORK *D_800DCB88;
extern int D_800DCB80;
void func_8004FB78(int *, int, int, int);

void func_8001F530(void) {
    int sp10[3];
    ESP_WORK *q;

    sp10[0] = D_800DCB88->x34;
    sp10[1] = D_800DCB88->x36;
    sp10[2] = D_800DCB88->x38;
    func_8004FB78(sp10, 2, 0x2000, 0);
    if (D_800DCB80 != 0) {
        q = D_800DCB88;
        q->flg0 = 0;
        q->be18 = 0;
    }
}
