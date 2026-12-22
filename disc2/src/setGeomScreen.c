/**
 * Sets the GTE projection distance (the H control register) with ctc2, which fixes the perspective
 * scale used when the geometry engine projects 3D coordinates onto the screen. Camera and rendering
 * code call it when the projection changes.
 */
void setGeomScreen(s32 screenDistance) {
    gte_SetGeomScreen_lib(screenDistance);
}
