/* Sets the GTE geometry offset (screen-origin fixed-point offset) to (x << 16, y << 16); used by cutscene, status-screen and other 2D drawing setup. */ void setGeomOffset(s32 x, s32 y) {
    gte_SetGeomOffset_lib(x, y);
}
