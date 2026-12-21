extern u8 gEspWorkEnd[];

/* One 0x7C-byte ESP work slot, as walked by espWorkClearSlot. */
typedef struct {
    u8 state;        /* 0x00 */
    u8 active;       /* 0x01 */
    u8 pad02[0x16];
    s16 unk18;       /* 0x18 */
    u8 pad1A[3];
    u8 id;           /* 0x1D */
    u8 pad1E[0x5E];
} EspSlot;

/* Deactivates every ESP work slot whose id matches Id, clearing its state byte
 * and its 0x18 word. */
void espWorkClearSlot(s32 Id) {
    EspSlot *p;
    EspSlot *end;

    end = (EspSlot *) gEspWorkEnd;
    p = (EspSlot *) ((u8 *) end - 0x2E80);
    do {
        p++;
        if (p->id == Id) {
            p->active = 0;
            p->state = 0;
            p->unk18 = 0;
        }
    } while (p != end);
}
