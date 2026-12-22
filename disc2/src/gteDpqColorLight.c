/* identical to func_8008DE5C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/**
 * GTE DpqColorLight wrapper: lights the colour vector at color using the normal at normal and the
 * brightness rgb, and stores the result to out.
 */
void gteDpqColorLight(s32 *normal, s32 *color, s32 rgb, s32 *out) {
    gte_DpqColorLight_lib(normal, color, rgb, out);
}
