struct U32S {
    s32 w;
} __attribute__((packed));

void *getCdPosition(void);

/**
 * Reads the current CD position: with a NULL output pointer it just returns the position pointer,
 * otherwise it copies the 4-byte position into *outPos and returns outPos.
 */
u32 *dsGetPosition(u32 *outPos) {
    u32 *result;

    if (outPos == NULL) {
        result = getCdPosition();
    } else {
        *(struct U32S *)outPos = *(struct U32S *)getCdPosition();
        result = outPos;
    }
    return result;
}
