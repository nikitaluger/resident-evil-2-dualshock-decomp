/**
 * Initializes a GPU LINE_F3 primitive header (3-point flat line).
 */
void initLineF3(void *prim) {
    *(s8 *)((s8 *)prim + 3) = 5;
    *(s8 *)((s8 *)prim + 7) = 0x48;
    *(s32 *)((s8 *)prim + 0x14) = 0x55555555;
}
