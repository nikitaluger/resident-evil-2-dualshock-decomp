/* identical to func_8008DE34 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/**
 * GTE LightColor wrapper: loads the three colour components from srcColor, runs the GTE LCOLOR command
 * and stores the lit result to dstColor.
 */
void gteLightColor(s32 *srcColor, s32 *dstColor) {
    gte_LightColor_lib(srcColor, dstColor);
}
