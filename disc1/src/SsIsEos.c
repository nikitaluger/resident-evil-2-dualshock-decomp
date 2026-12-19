typedef struct {
    unsigned char pad[0x14];
    unsigned char f14;
    unsigned char rest[0xB0 - 0x15];
} ESP_WORK;

extern ESP_WORK *gSeqChannels[];

unsigned char SsIsEos(short arg0, short arg1) {
    ESP_WORK *p;

    p = gSeqChannels[arg0];
    p += arg1;
    return p->f14;
}
