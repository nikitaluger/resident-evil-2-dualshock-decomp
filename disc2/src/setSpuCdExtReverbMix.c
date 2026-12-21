/* identical to func_8007CE70 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 setSpuCommonAttr(s32 *, s32);

/**
 * Sets a CD (source 0) or external-audio (source 1) SPU common attribute (control 0=mix, 1=reverb) to
 * value and applies it via setSpuCommonAttr.
 */
void setSpuCdExtReverbMix(s32 source, s32 control, s32 value) {
    s32 attr[10];
    s32 src;
    s32 ctrl;
    s32 maskedControl;

    if (!(source & 0xFF)) {
        maskedControl = control & 0xFF;
        if (maskedControl == 0) {
            attr[0] = 0x200;
            attr[6] = value & 0xFF;
        }
        if (maskedControl == 1) {
            attr[0] = 0x100;
            attr[5] = value & 0xFF;
        }
    }
    src = source & 0xFF;
    ctrl = control & 0xFF;
    if (src == 1) {
        if (ctrl == 0) {
            attr[0] = 0x2000;
            attr[9] = value & 0xFF;
        }
        if (ctrl == src) {
            attr[0] = 0x1000;
            attr[8] = value & 0xFF;
        }
    }
    setSpuCommonAttr(attr, ctrl);
}
