/**
 * Loads four screen-space Z values into the GTE, runs the four-point depth average (AVSZ4) and returns
 * the resulting average depth (OTZ), used when sorting a quad into the ordering table.
 */
s32 gteSquare0(s32 sz0, s32 sz1, s32 sz2, s32 sz3) {
    s32 result;
    gte_ldsz4(sz0, sz1, sz2, sz3);
    gte_avsz4_wait();
    gte_getotz(result);
    return result;
}
