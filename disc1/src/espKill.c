struct ESP_WORK {
    u8 mseq0;
    u8 mseq1;
    u8 pad2[0x16];
    u16 beFlg;
    u8 pad1A[2];
    u8 id;
    u8 pad1D;
    u8 type;
    u8 pad1F[0x4D];
    void *pMat;
    u8 pad70[0xC];
};

extern struct ESP_WORK gEspSlots[];

/**
 * Kills (deactivates) ESP effect slots, the original source's Esp_kill.
 * A slot is killed when its effect id and type match, plus its material
 * pointer when pMat is given; a killed slot has its move sequence and
 * active flag cleared. The slot table holds 0x60 entries.
 */
void espKill(s32 id, s32 tp, void *pMat) {
    u32 i;
    struct ESP_WORK *p;

    i = 0;
    if (pMat != NULL) {
        id &= 0xFF;
        tp &= 0xFF;
        p = gEspSlots;
        do {
            if ((p->id == id) && (p->type == tp) && (p->pMat == pMat)) {
                p->mseq1 = 0;
                p->mseq0 = 0;
                p->beFlg = 0;
            }
            i++;
            p++;
        } while (i < 0x60);
        return;
    }
    id &= 0xFF;
    tp &= 0xFF;
    p = gEspSlots;
    do {
        if ((p->id == id) && (p->type == tp)) {
            p->mseq1 = 0;
            p->mseq0 = 0;
            p->beFlg = 0;
        }
        i++;
        p++;
    } while (i < 0x60);
}
