/**
 * Sets the GTE geometry offset registers (OFX/OFY, the screen centre) from x and y. Thin wrapper over
 * the Psy-Q gte_SetGeomOffset macro used by the drawing setup paths.
 */
void setGeomOffset(s32 x, s32 y) {
    gte_SetGeomOffset_lib(x, y);
}
