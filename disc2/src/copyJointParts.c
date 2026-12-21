typedef struct { u8 b[8]; } B8;

typedef struct {
    u8 pad0[0x107];
    u8 partCount;      /* 0x107: number of joint-part records */
    u8 pad108[0x198 - 0x108];
    u8 *parts;         /* 0x198: live part records */
    u8 pad19C[0x1A4 - 0x19C];
    u8 *partsCopy;     /* 0x1A4: shadow records for the mirror pass */
} JointParts;

/** Copies the joint-part records from the live part buffer to the shadow
 *  buffer used by the mirror render pass: partCount records of 0xAC bytes,
 *  each copying the fields the mirrored pass needs. */
void copyJointParts(JointParts *pWork) {
    u8 *src;
    u8 *dst;
    u8 *srcField;
    u8 *dstField;
    s32 count;
    s32 w0, w1, w2, w3;

    src = pWork->parts;
    dst = pWork->partsCopy;
    count = pWork->partCount;
    dstField = dst + 0xA8;
    srcField = src + 0xA8;
    __repair_rows: {
        *(s32 *)dst = *(s32 *)src;

        w0 = ((s32 *)(srcField - 0x90))[0];
        w1 = ((s32 *)(srcField - 0x90))[1];
        w2 = ((s32 *)(srcField - 0x90))[2];
        w3 = ((s32 *)(srcField - 0x90))[3];
        ((s32 *)(dstField - 0x90))[0] = w0;
        ((s32 *)(dstField - 0x90))[1] = w1;
        ((s32 *)(dstField - 0x90))[2] = w2;
        ((s32 *)(dstField - 0x90))[3] = w3;

        w0 = ((s32 *)(srcField - 0x80))[0];
        w1 = ((s32 *)(srcField - 0x80))[1];
        w2 = ((s32 *)(srcField - 0x80))[2];
        w3 = ((s32 *)(srcField - 0x80))[3];
        ((s32 *)(dstField - 0x80))[0] = w0;
        ((s32 *)(dstField - 0x80))[1] = w1;
        ((s32 *)(dstField - 0x80))[2] = w2;
        ((s32 *)(dstField - 0x80))[3] = w3;

        w0 = ((s32 *)(srcField - 0x60))[0];
        w1 = ((s32 *)(srcField - 0x60))[1];
        w2 = ((s32 *)(srcField - 0x60))[2];
        w3 = ((s32 *)(srcField - 0x60))[3];
        ((s32 *)(dstField - 0x60))[0] = w0;
        ((s32 *)(dstField - 0x60))[1] = w1;
        ((s32 *)(dstField - 0x60))[2] = w2;
        ((s32 *)(dstField - 0x60))[3] = w3;

        w0 = ((s32 *)(srcField - 0x50))[0];
        w1 = ((s32 *)(srcField - 0x50))[1];
        w2 = ((s32 *)(srcField - 0x50))[2];
        w3 = ((s32 *)(srcField - 0x50))[3];
        ((s32 *)(dstField - 0x50))[0] = w0;
        ((s32 *)(dstField - 0x50))[1] = w1;
        ((s32 *)(dstField - 0x50))[2] = w2;
        ((s32 *)(dstField - 0x50))[3] = w3;

        *(s32 *)(dstField - 0x34) = *(s32 *)(srcField - 0x34);
        *(s32 *)(dstField - 0x14) = *(s32 *)(srcField - 0x14);

        *(u16 *)(dstField - 0x24) = *(u16 *)(srcField - 0x24);
        *(u8 *)(dstField - 0x2F) = *(u8 *)(srcField - 0x2F);
        *(u8 *)(dstField - 0x2E) = *(u8 *)(srcField - 0x2E);
        *(u16 *)(dstField - 0x22) = *(u16 *)(srcField - 0x22);

        *(B8 *)(dstField - 0x1C) = *(B8 *)(srcField - 0x1C);
        *(B8 *)(dstField - 0x2C) = *(B8 *)(srcField - 0x2C);
        *(B8 *)(dstField - 0x40) = *(B8 *)(srcField - 0x40);
        *(B8 *)(dstField - 0x70) = *(B8 *)(srcField - 0x70);

        *(s32 *)(dstField - 0x10) = *(s32 *)(srcField - 0x10);
        src += 0xAC;
        *(s32 *)(dstField - 0xC) = *(s32 *)(srcField - 0xC);
        count--;
        *(s32 *)(dstField - 8) = *(s32 *)(srcField - 8);
        dst += 0xAC;
        *(s32 *)(dstField - 4) = *(s32 *)(srcField - 4);
        w0 = *(s32 *)(srcField);
        srcField += 0xAC;
        *(s32 *)(dstField) = w0;
        dstField += 0xAC;
    }
    if (count != 0) goto __repair_rows;
}
