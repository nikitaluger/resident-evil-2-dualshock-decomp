/* identical to func_80079498 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern void *gSpuRegisterBase;
extern volatile s32 g_spuKonState;
extern volatile s32 g_spuKeyQueue;
extern volatile s32 spuRegisterQueueMask;
extern volatile s32 spuEnv;
extern volatile u16 g_spuKonQueue[];
extern volatile u16 g_spuKonQueueHi;
extern volatile u16 g_spuKoffQueue;
extern volatile u16 g_spuKoffQueueHi;

/**
 * Applies a 24-bit voice mask to the SPU key register: op 1 keys the voices on, op 0 keys them off.
 * Depending on spuEnv it either writes the SPU registers immediately or stages the values in the
 * deferred register queue, and it keeps the key-state and queue shadow copies consistent. Returns
 * nothing.
 */
void spuKeyOnOff(s32 op, s32 voiceMask) {
    s32 konShadow;
    u32 mask;
    u16 maskLo;
    u32 maskHiWord;
    u16 maskHi;
    volatile u16 *shadowPtr;
    volatile u16 *queuePtr;
    s32 temp_a0;

    mask = voiceMask & 0xFFFFFF;
    maskLo = mask;
    maskHiWord = mask >> 16;
    maskHi = maskHiWord;
    if (op != 0) {
        if (op == 1) {
            if (spuEnv & 1) {
                queuePtr = &g_spuKonQueue[0];
                *queuePtr = maskLo;
                g_spuKonQueueHi = maskHi;
                spuRegisterQueueMask |= 1;
                g_spuKeyQueue |= mask;
                if (g_spuKoffQueue & mask) {
                    g_spuKoffQueue &= ~mask;
                }
                if (g_spuKoffQueueHi & maskHiWord) {
                    g_spuKoffQueueHi &= ~maskHiWord;
                }
            } else {
                konShadow = g_spuKonState | mask;
                *(volatile u16 *)((s8 *)gSpuRegisterBase + 0x188) = maskLo;
                *(volatile u16 *)((s8 *)gSpuRegisterBase + 0x18A) = maskHi;
                goto block_14;
            }
        }
    } else if (spuEnv & 1) {
        g_spuKoffQueue = maskLo;
        g_spuKoffQueueHi = maskHi;
        spuRegisterQueueMask |= 1;
        g_spuKeyQueue &= ~mask;
        shadowPtr = (u16 *)&g_spuKonQueue[0]; do { } while (0);
        if (*shadowPtr & mask) {
            *shadowPtr &= ~mask;
        }
        if (g_spuKonQueueHi & maskHiWord) {
            g_spuKonQueueHi &= ~maskHiWord;
        }
    } else {
        *(u16 *)((s8 *)gSpuRegisterBase + 0x18C) = maskLo;
        *(u16 *)((s8 *)gSpuRegisterBase + 0x18E) = maskHi;
        spu79498_final284(konShadow, mask);
block_14:
        g_spuKonState = konShadow;
    }
}
