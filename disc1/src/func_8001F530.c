typedef struct {
    unsigned char flg0;
    unsigned char pad1[0x17];
    short be18;
    unsigned char pad1A[0x1A];
    short x34;
    short x36;
    short x38;
} ESP_WORK;

extern ESP_WORK *gEspCurrent;
extern int gScaCollisionFlags;
void scaCheckFloor(int *, int, int, int);

void func_8001F530(void) {
    int sp10[3];
    ESP_WORK *q;

    sp10[0] = gEspCurrent->x34;
    sp10[1] = gEspCurrent->x36;
    sp10[2] = gEspCurrent->x38;
    scaCheckFloor(sp10, 2, 0x2000, 0);
    if (gScaCollisionFlags != 0) {
        q = gEspCurrent;
        q->flg0 = 0;
        q->be18 = 0;
    }
}
