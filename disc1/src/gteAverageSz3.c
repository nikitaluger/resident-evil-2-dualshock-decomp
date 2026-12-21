/**
 * Averages three screen Z values via the GTE and returns the resulting OTZ.
 */
s32 gteAverageSz3(s32 sz0, s32 sz1, s32 sz2) {
    s32 otz;

    gte_ldsz3(sz0, sz1, sz2);
    gte_avsz3_wait();
    gte_getotz(otz);
    return otz;
}
