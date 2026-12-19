extern volatile u16 *gIntMaskPtr;

u16 func_80086200(u16 arg0) {
    u16 temp_v0;

    temp_v0 = *gIntMaskPtr;
    *gIntMaskPtr = arg0;
    return temp_v0;
}
