/**
 * Applies the GTE depth-cue color-light operation on the given vectors and RGB value, storing the
 * result to the output.
 */
void gteDpqColorLight(s32 *p, s32 *q, s32 rgb, s32 *o) {
    gte_DpqColorLight_lib(p, q, rgb, o);
}
