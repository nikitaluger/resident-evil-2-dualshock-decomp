extern u8 gIdentityMatrix[];

typedef struct {
    s32 w[8];
} MatrixBlock;

/**
 * Initializes one node of the actor's parts work: copies the identity matrix
 * into the node's transform block, clears its vectors and flags, points its
 * two buffer links at the data at partsWork + 0x764, and stores the node's
 * placement values.  The actor's part type (actor[8]) selects which node slot
 * and which placement values are used.
 */
void initPartsNode(u8 *actor) {
    u8 *partsWork = *(u8 **)(actor + 0x198);
    u8 *node = partsWork + 0xAC0;
    u8 *bufferBase;

    *(MatrixBlock *)(partsWork + 0xAD8) = *(MatrixBlock *)gIdentityMatrix;

    bufferBase = partsWork + 0x764;
    if ((actor[8] & 1) != 0 && actor[8] < 0xA) {
        ((s32 *)(partsWork + 0xD9C))[0] = -0xD6;
        ((s32 *)(partsWork + 0xDA0))[0] = 0x188;
        ((s32 *)(partsWork + 0xDA4))[0] = 0;
        node = partsWork + 0xD70;
    } else if (actor[8] == 0xE) {
        node += 0xAC;
        ((s32 *)(node + 0x2C))[0] = -0xD6;
        ((s32 *)(node + 0x30))[0] = 0x188;
        ((s32 *)(node + 0x34))[0] = 0;
    } else {
        ((s32 *)(node + 0x2C))[0] = -0xC5;
        ((s32 *)(node + 0x30))[0] = 0x18B;
        ((s32 *)(node + 0x34))[0] = -1;
    }
    ((s32 *)node)[0] = 1;
    ((s16 *)(node + 0x84))[0] = 0;
    node[0x79] = 0;
    node[0x7A] = 0;
    ((s16 *)(node + 0x86))[0] = 0;
    ((void **)(node + 0x74))[0] = bufferBase + 0x48;
    ((void **)(node + 0x94))[0] = bufferBase;
    ((s16 *)(node + 0x68))[0] = 0;
    ((s16 *)(node + 0x6A))[0] = 0;
    ((s16 *)(node + 0x6C))[0] = 0;
}
