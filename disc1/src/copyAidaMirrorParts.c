typedef struct { u8 b[8]; } B8;

/**
 * Copies each 0xAC-byte part record from the model's joint array (offset 0x198) to the mirrored
 * joint array (offset 0x1A4), for the part count stored at offset 0x107. Each record's matrix,
 * flags, colours and texture fields are copied field by field.
 */
void copyAidaMirrorParts(void *work) {
    u8 *src;
    u8 *dst;
    u8 *srcEnd;
    u8 *dstEnd;
    s32 count;
    s32 w0, w1, w2, w3;

    src = *(u8 **)((u8 *)work + 0x198);
    dst = *(u8 **)((u8 *)work + 0x1A4);
    count = *(u8 *)((u8 *)work + 0x107);
    dstEnd = dst + 0xA8;
    srcEnd = src + 0xA8;
    __repair_rows: {
        *(s32 *)dst = *(s32 *)src;

        w0 = ((s32 *)(srcEnd - 0x90))[0];
        w1 = ((s32 *)(srcEnd - 0x90))[1];
        w2 = ((s32 *)(srcEnd - 0x90))[2];
        w3 = ((s32 *)(srcEnd - 0x90))[3];
        ((s32 *)(dstEnd - 0x90))[0] = w0;
        ((s32 *)(dstEnd - 0x90))[1] = w1;
        ((s32 *)(dstEnd - 0x90))[2] = w2;
        ((s32 *)(dstEnd - 0x90))[3] = w3;

        w0 = ((s32 *)(srcEnd - 0x80))[0];
        w1 = ((s32 *)(srcEnd - 0x80))[1];
        w2 = ((s32 *)(srcEnd - 0x80))[2];
        w3 = ((s32 *)(srcEnd - 0x80))[3];
        ((s32 *)(dstEnd - 0x80))[0] = w0;
        ((s32 *)(dstEnd - 0x80))[1] = w1;
        ((s32 *)(dstEnd - 0x80))[2] = w2;
        ((s32 *)(dstEnd - 0x80))[3] = w3;

        w0 = ((s32 *)(srcEnd - 0x60))[0];
        w1 = ((s32 *)(srcEnd - 0x60))[1];
        w2 = ((s32 *)(srcEnd - 0x60))[2];
        w3 = ((s32 *)(srcEnd - 0x60))[3];
        ((s32 *)(dstEnd - 0x60))[0] = w0;
        ((s32 *)(dstEnd - 0x60))[1] = w1;
        ((s32 *)(dstEnd - 0x60))[2] = w2;
        ((s32 *)(dstEnd - 0x60))[3] = w3;

        w0 = ((s32 *)(srcEnd - 0x50))[0];
        w1 = ((s32 *)(srcEnd - 0x50))[1];
        w2 = ((s32 *)(srcEnd - 0x50))[2];
        w3 = ((s32 *)(srcEnd - 0x50))[3];
        ((s32 *)(dstEnd - 0x50))[0] = w0;
        ((s32 *)(dstEnd - 0x50))[1] = w1;
        ((s32 *)(dstEnd - 0x50))[2] = w2;
        ((s32 *)(dstEnd - 0x50))[3] = w3;

        *(s32 *)(dstEnd - 0x34) = *(s32 *)(srcEnd - 0x34);
        *(s32 *)(dstEnd - 0x14) = *(s32 *)(srcEnd - 0x14);

        *(u16 *)(dstEnd - 0x24) = *(u16 *)(srcEnd - 0x24);
        *(u8 *)(dstEnd - 0x2F) = *(u8 *)(srcEnd - 0x2F);
        *(u8 *)(dstEnd - 0x2E) = *(u8 *)(srcEnd - 0x2E);
        *(u16 *)(dstEnd - 0x22) = *(u16 *)(srcEnd - 0x22);

        *(B8 *)(dstEnd - 0x1C) = *(B8 *)(srcEnd - 0x1C);
        *(B8 *)(dstEnd - 0x2C) = *(B8 *)(srcEnd - 0x2C);
        *(B8 *)(dstEnd - 0x40) = *(B8 *)(srcEnd - 0x40);
        *(B8 *)(dstEnd - 0x70) = *(B8 *)(srcEnd - 0x70);

        *(s32 *)(dstEnd - 0x10) = *(s32 *)(srcEnd - 0x10);
        src += 0xAC;
        *(s32 *)(dstEnd - 0xC) = *(s32 *)(srcEnd - 0xC);
        count--;
        *(s32 *)(dstEnd - 8) = *(s32 *)(srcEnd - 8);
        dst += 0xAC;
        *(s32 *)(dstEnd - 4) = *(s32 *)(srcEnd - 4);
        w0 = *(s32 *)(srcEnd);
        srcEnd += 0xAC;
        *(s32 *)(dstEnd) = w0;
        dstEnd += 0xAC;
    }
    if (count != 0) goto __repair_rows;
}
