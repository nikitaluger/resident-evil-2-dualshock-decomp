/* identical to func_8007A4BC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char pad[0x14];
    unsigned char f14;
    unsigned char rest[0xB0 - 0x15];
} ESP_WORK;

extern ESP_WORK *gSeqTrackWork[];

unsigned char isSeqTrackPlaying(short arg0, short arg1) {
    ESP_WORK *p;

    p = gSeqTrackWork[arg0];
    p += arg1;
    return p->f14;
}
