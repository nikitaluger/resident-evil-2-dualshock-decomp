extern void *spuRegs;
extern volatile s32 gSpuKeyOnMirror;
extern volatile s32 gSpuKeyOnDeferred;
extern volatile s32 gSpuKeyPendingFlag;
extern volatile s32 gSpuKeyMode;
extern volatile u16 gSpuKeyOnShadowLo[];
extern volatile u16 gSpuKeyOnShadowHi;
extern volatile u16 gSpuKeyOffShadowLo;
extern volatile u16 gSpuKeyOffShadowHi;

/** Keys SPU voices on or off: onOff 0 = key off, 1 = key on, voiceMask is the
 *  24-bit voice mask. When gSpuKeyMode bit 0 is set the change is only recorded
 *  in the shadow registers for the sound handler to flush later; otherwise it is
 *  written straight to the SPU key registers and the key-on mirror is updated. */
void spuSetKey(s32 onOff, s32 voiceMask) {
    s32 newKeyOnStatus;
    u32 mask24;
    u16 maskLo;
    u32 maskHi;
    u16 maskHi2;
    volatile u16 *keyOnShadow1;
    volatile u16 *keyOnShadow0;

    mask24 = voiceMask & 0xFFFFFF;
    maskLo = mask24;
    maskHi = mask24 >> 16;
    maskHi2 = maskHi;
    if (onOff != 0) {
        if (onOff == 1) {
            if (gSpuKeyMode & 1) {
                keyOnShadow0 = &gSpuKeyOnShadowLo[0];
                *keyOnShadow0 = maskLo;
                gSpuKeyOnShadowHi = maskHi2;
                gSpuKeyPendingFlag |= 1;
                gSpuKeyOnDeferred |= mask24;
                if (gSpuKeyOffShadowLo & mask24) {
                    gSpuKeyOffShadowLo &= ~mask24;
                }
                if (gSpuKeyOffShadowHi & maskHi) {
                    gSpuKeyOffShadowHi &= ~maskHi;
                }
            } else {
                newKeyOnStatus = gSpuKeyOnMirror | mask24;
                *(volatile u16 *)((s8 *)spuRegs + 0x188) = maskLo;
                *(volatile u16 *)((s8 *)spuRegs + 0x18A) = maskHi2;
                goto block_14;
            }
        }
    } else if (gSpuKeyMode & 1) {
        gSpuKeyOffShadowLo = maskLo;
        gSpuKeyOffShadowHi = maskHi2;
        gSpuKeyPendingFlag |= 1;
        gSpuKeyOnDeferred &= ~mask24;
        keyOnShadow1 = (u16 *)&gSpuKeyOnShadowLo[0]; do { } while (0);
        if (*keyOnShadow1 & mask24) {
            *keyOnShadow1 &= ~mask24;
        }
        if (gSpuKeyOnShadowHi & maskHi) {
            gSpuKeyOnShadowHi &= ~maskHi;
        }
    } else {
        *(u16 *)((s8 *)spuRegs + 0x18C) = maskLo;
        *(u16 *)((s8 *)spuRegs + 0x18E) = maskHi2;
        spu79498_final284(newKeyOnStatus, mask24);
block_14:
        gSpuKeyOnMirror = newKeyOnStatus;
    }
}
