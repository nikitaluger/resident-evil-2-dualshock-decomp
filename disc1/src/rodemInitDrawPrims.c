extern u8 gCbufId[];
extern s32 *gRodemWorkBuf;

void initDrawModePrim(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void addPrimToList(void *arg0, void *arg1);

void rodemInitDrawPrims(void) {
    s32 com;
    s32 count;
    u8 *bytep;
    u8 *desc;
    s32 offset;
    s32 t;
    s32 t2;

    com = (s32) gRodemWorkBuf;
    count = 8;
    bytep = gCbufId;
    desc = bytep - 0x2394;
    offset = 0x60;
    do {
        desc -= 4;
        offset -= 0xC;
        t = (*bytep * 0x60) + 0x19C0;
        initDrawModePrim((void *) (com + t + offset), 0, 0, 0x85, 0);
        count--;
        t2 = (*bytep * 0x60) + 0x19C0;
        addPrimToList((void *) ((*bytep << 12) + (s32) desc), (void *) (com + t2 + offset));
    } while (count != 0);
}
