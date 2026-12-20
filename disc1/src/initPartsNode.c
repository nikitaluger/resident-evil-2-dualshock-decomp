extern u8 gIdentityMatrix[];

typedef struct {
    s32 w[8];
} Blk;

/**
 * Initialises a limb node of an actor's parts block. It sets one of the block's matrices to identity,
 * chooses the node's translation from the actor's part/state code (byte at offset 8), clears the
 * node's rotation and scale, and links the node into the parts hierarchy.
 */
void initPartsNode(u8 *actor) {
    u8 *parts = *(u8 **)(actor + 0x198);
    u8 *node = parts + 0xAC0;
    u8 *hierarchy;

    *(Blk *)(parts + 0xAD8) = *(Blk *)gIdentityMatrix;

    hierarchy = parts + 0x764;
    if ((actor[8] & 1) != 0 && actor[8] < 0xA) {
        ((s32 *)(parts + 0xD9C))[0] = -0xD6;
        ((s32 *)(parts + 0xDA0))[0] = 0x188;
        ((s32 *)(parts + 0xDA4))[0] = 0;
        node = parts + 0xD70;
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
    ((void **)(node + 0x74))[0] = hierarchy + 0x48;
    ((void **)(node + 0x94))[0] = hierarchy;
    ((s16 *)(node + 0x68))[0] = 0;
    ((s16 *)(node + 0x6A))[0] = 0;
    ((s16 *)(node + 0x6C))[0] = 0;
}
