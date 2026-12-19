/* identical to func_8004A414 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void func_800769B8(u8 *, u8 *, s32);
void func_8005A310(void);

typedef struct {
    s32 f0;
    s32 f4;
} Queue;

typedef struct {
    s32 f0;
    s32 f4;
} Entry;

typedef struct {
    u8 pad0[8];
    u8 *f8;
    s32 fC;
    u8 *f10;
    u8 pad14[0x60 - 0x14];
    Queue *q60;
} Room;

typedef struct {
    u8 pad0[0x213C];
    Room *room;
    u8 pad2140[4];
    u8 *f2144;
    u8 pad2148[0x3988 - 0x2148];
    s32 f3988;
} Game;

extern Game D_800CC1A0;

#define ENTRY(idx_) ((Entry *)((u8 *)pG->room->q60 + (idx_) * 8 + pG->room->q60->f0))

void func_8004A3EC(void) {
    Game *pG;
    u32 count;
    s32 pos;
    s32 kept;
    u32 last;
    u32 i;
    s32 cur;
    s32 len;
    s32 delta;
    s32 adv;
    s32 shift;
    u8 *dst;
    s32 pad[2];
    Queue *q;

    pG = &D_800CC1A0;
    if (pG->room->q60 != NULL) {
        count = (u32)pG->room->q60->f4;
        pos = ENTRY(0)->f0;
        kept = 0;
        if (count != 0) {
            last = count - 1;
            i = 0;
            do {
                cur = ENTRY(i)->f0;
                if (pG->f3988 >= 0) {
                    if (pos != cur) {
                        if (i != last) {
                            len = ENTRY(i + 1)->f4 - cur;
                        } else {
                            len = pG->room->q60->f0 - cur;
                        }
                        func_800769B8((u8 *)pG->room->q60 + pos, (u8 *)pG->room->q60 + cur, len);
                        delta = cur - pos;
                        ENTRY(kept)->f0 = ENTRY(i)->f0 - delta;
                        *(s32 *)((s32)pG->room->q60->f0 + ((s32)(u8 *)pG->room->q60 + kept * 8) + 4) = *(s32 *)((s32)pG->room->q60->f0 + ((s32)(u8 *)pG->room->q60 + i * 8) + 4) - delta;
                    }
                    if (i != last) {
                        adv = ENTRY(i + 1)->f0 - cur;
                    } else {
                        adv = pG->room->q60->f0 - cur;
                    }
                    pos += adv;
                    kept += 1;
                }
                i += 1;
                pG->f3988 = pG->f3988 * 2;
            } while (i < count);
        }
        func_800769B8((u8 *)pG->room->q60 + pos, (u8 *)pG->room->q60 + pG->room->q60->f0, kept * 8);
        pG->room->q60->f0 = pos;
        pG->room->q60->f4 = kept;
        pos += kept * 8;
        dst = (u8 *)pG->room->q60 + pos;
        shift = (s32)(pG->room->f8 - dst);
        func_800769B8(dst, pG->room->f8, (s32)(pG->room->f10 - pG->room->f8));
        pG->room->f8 -= shift;
        pG->room->fC -= shift;
        pG->f2144 = pG->room->f10 - shift;
        func_8005A310();
    }
}
