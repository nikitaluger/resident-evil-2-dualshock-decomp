/**
 * Loads RGB back-color values into the GTE back-color registers.
 */
void Set_back_color(s32 r, s32 g, s32 b) {
    gte_SetBackColor_lib(r, g, b);
}
