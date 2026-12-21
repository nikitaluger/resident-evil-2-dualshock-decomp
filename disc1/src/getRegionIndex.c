/* Classifies value against three boundaries: returns 0 below lo1, 1 below lo2, 2 below lo3, else 3. */ s32 getRegionIndex(u32 value, u32 lo1, u32 lo2, u32 lo3) {
    if (value < lo1) {
        return 0;
    }
    if (value < lo2) {
        return 1;
    }
    if (value < lo3) {
        return 2;
    }
    return 3;
}
