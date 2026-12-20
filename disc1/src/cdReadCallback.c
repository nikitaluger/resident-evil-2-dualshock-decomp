s32 func_8008BEDC(u8 *arg0, s32 arg1);
s32 CdPosToInt(u8 *arg0);
void mem_cpy(u8 *dst, u8 *src, s32 size);
void setDsCommandHook(s32 arg0);
void setDsEventHook(s32 arg0);

typedef struct SCd1376C {
    /* 0x000 */ s8 state;
    /* 0x001 */ u8 pad001[3];
    /* 0x004 */ u8 pad004[8];
    /* 0x00C */ u32 unk_0C;
    /* 0x010 */ u32 unk_10;
    /* 0x014 */ u8 pad014[4];
    /* 0x018 */ u16 unk_18;
    /* 0x01A */ u16 unk_1A;
    /* 0x01C */ u8 pad01C[3];
    /* 0x01F */ u8 chk;
    /* 0x020 */ u32 unk_20;
    /* 0x024 */ u8 pad024[4];
    /* 0x028 */ s32 unk_28;
    /* 0x02C */ u8 pad02C[4];
    /* 0x030 */ u8 *ptr30;
    /* 0x034 */ u8 pad034;
    /* 0x035 */ u8 unk_35;
    /* 0x036 */ u8 pad036[0x12];
    /* 0x048 */ u8 buf[0x800];
    /* 0x848 */ u8 pad848[0xC];
    /* 0x854 */ u8 *ptr854;
    /* 0x858 */ u8 cnt858;
    /* 0x859 */ u8 pad859[3];
    /* 0x85C */ u8 flags[12];
    /* 0x868 */ s16 sizes[12];
} SCd1376C;

extern SCd1376C D_800D5300;
extern u8 D_800D5303[];
extern u8 D_800D5B58;

/**
 * CD read callback that handles sector-ready and completion interrupts: validates sector position,
 * reads data into the destination buffer or ring buffer, updates checksums/counters, and advances CD
 * read state.
 */
void cdReadCallback(s32 arg0) {
    SCd1376C *g = &D_800D5300;
    s32 idx = D_800D5B58;
    s32 n = 4;
    u8 *p;

    if ((arg0 & 0xFF) == 5) {
        setDsCommandHook(0);
        setDsEventHook(0);
        g->state = 2;
        return;
    }
    if ((arg0 & 0xFF) == 1) {
        while (func_8008BEDC(g->buf, 3) == 0) {
        }
        if (g->unk_28 != CdPosToInt(g->buf)) {
            g->state = 3;
            return;
        }
        g->unk_28 += 1;
        g->unk_35 = 0;
        g->unk_18 -= 1;
        g->unk_1A += 1;
        if (D_800D5303[0] == 1) {
            if ((u32) g->unk_0C >= 0x801U) {
                while (func_8008BEDC(g->ptr30, 0x200) == 0) {
                }
                p = g->ptr30;
                g->unk_0C -= 0x800;
                g->unk_10 += 0x800;
                do {
                    g->chk ^= *(u32 *) p;
                    p += 0x200;
                    g->unk_20 += 0x200;
                } while (--n != 0);
                g->ptr30 += 0x800;
                return;
            }
            while (func_8008BEDC(g->buf, 0x200) == 0) {
            }
            p = g->buf;
            mem_cpy(g->ptr30, p, (s32) g->unk_0C);
            g->unk_10 += g->unk_0C;
            g->unk_0C = 0;
            do {
                g->chk ^= *(u32 *) p;
                p += 0x200;
                g->unk_20 += 0x200;
            } while (g->unk_20 < g->unk_10);
            setDsEventHook(0);
            return;
        }
        if (D_800D5303[0] == 2) {
            if (g->flags[idx] != 0) {
                g->state = 5;
                return;
            }
            while (func_8008BEDC(g->ptr854 + (idx << 11), 0x200) == 0) {
            }
            g->flags[idx] = 1;
            if ((u32) g->unk_0C >= 0x801U) {
                g->unk_0C -= 0x800;
                g->sizes[idx] = 0x800;
                p = g->ptr854 + (idx << 11);
                g->unk_10 += 0x800;
                do {
                    g->chk ^= *(u32 *) p;
                    p += 0x200;
                    g->unk_20 += 0x200;
                } while (--n != 0);
            } else {
                g->sizes[idx] = (s16) g->unk_0C;
                g->unk_10 += g->unk_0C;
                g->unk_0C = 0;
                p = g->ptr854 + (idx << 11);
                do {
                    g->chk ^= *(u32 *) p;
                    p += 0x200;
                    g->unk_20 += 0x200;
                } while (g->unk_20 < g->unk_10);
                setDsEventHook(0);
            }
            g->cnt858 += 1;
            if (g->cnt858 == 0xC) {
                g->cnt858 = 0;
            }
        }
    }
}
