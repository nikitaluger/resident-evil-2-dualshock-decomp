/**
 * Initializes the 160 status-screen item sprites at 0x80199600: each one gets
 * tag length 4, the SPRT primitive code 0x64, a gray color and an 8x9 size.
 * statusScreenMain calls this before statusItemDisp builds the item list.
 */
void initStatusItemSprtBlock(void) {
    register SprtPrim *sp;
    register u32 i;

    sp = (SprtPrim *)0x80199600;
    i = 160;
    do {
        i--;
        sp->tag[3] = 4;
        sp->code = 0x64;
        sp->r0 = 0x80;
        sp->g0 = 0x80;
        sp->b0 = 0x80;
        sp->w = 8;
        sp->h = 9;
        sp++;
    } while (i != 0);
}
