/* identical to func_80056E5C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/**
 * Executes one 10-byte command from the parts command stream at pWork->0x1C. The opcode in command
 * byte 1 selects which part-update flags to set on the actor at 0x154, three s16 parameters are copied
 * to the actor's 0x170/0x172/0x174 fields (opcode 5 remaps the first and forces the second to
 * -0x8000), and the last halfword is stored in the parts work at 0xA4 before the stream pointer
 * advances. Always returns 1.
 */
s32 execPartsCommand(void *pWork) {
    s32 cmdParam3;
    s16 angle;
    s16 var_v0;
    s32 cmdParam0;
    s32 cmdParam1;
    s32 cmdParam2;
    u32 command;
    void *pActor;
    void *pParts;
    void *pCmd;

    pActor = *(void **)((s8 *)pWork + 0x154);
    command = *(u8 *)((s8 *)(*(void **)((s8 *)pWork + 0x1C)) + 1);
    *(u8 *)((s8 *)pActor + 0x1C0) = 0x80;
    pCmd = *(void **)((s8 *)pWork + 0x1C);
    pParts = (void *)((s8 *)(*(s32 *)((s8 *)pActor + 0x198)) + 0x560);
    cmdParam0 = *(s16 *)((s8 *)pCmd + 2);
    cmdParam1 = *(s16 *)((s8 *)pCmd + 4);
    cmdParam2 = *(s16 *)((s8 *)pCmd + 6);
    cmdParam3 = *(s16 *)((s8 *)pCmd + 8);
    switch (command) {
    case 0:
        *(u8 *)((s8 *)pActor + 0x1C0) |= 0x12;
        break;
    case 1:
        *(u8 *)((s8 *)pActor + 0x1C0) |= 0x4;
        break;
    case 2:
        *(u8 *)((s8 *)pActor + 0x1C0) |= 0x8;
        break;
    case 3:
        *(u8 *)((s8 *)pActor + 0x1C0) |= 0x2A;
        break;
    case 4:
        *(u8 *)((s8 *)pActor + 0x1C0) |= 0x58;
        break;
    case 5:
        *(u8 *)((s8 *)pActor + 0x1C0) |= 0x4;
        break;
    case 6:
        *(u8 *)((s8 *)pActor + 0x1C0) = 0;
        break;
    }
    *(s16 *)((s8 *)pActor + 0x170) = (s16)cmdParam0;
    *(s16 *)((s8 *)pActor + 0x172) = (s16)cmdParam1;
    *(s16 *)((s8 *)pActor + 0x174) = (s16)cmdParam2;
    if (command == 5) {
        angle = *(s16 *)((s8 *)pActor + 0x170);
        switch (angle) {
        case 1:
            *(s16 *)((s8 *)pActor + 0x170) = 0;
            break;
        case 2:
            *(s16 *)((s8 *)pActor + 0x170) = 1;
            break;
        default:
            *(s16 *)((s8 *)pActor + 0x170) = (s16) (*(u16 *)((s8 *)pActor + 0x172) + 2);
            break;
        }
        *(s16 *)((s8 *)pActor + 0x172) = -0x8000;
    }
    *(u8 *)((s8 *)pParts + 0xA4) = (s8)cmdParam3;
    *(u8 *)((s8 *)pParts + 0xA5) = (s8)((u32)cmdParam3 >> 8);
    *(void **)((s8 *)pWork + 0x1C) = (s8 *)(*(void **)((s8 *)pWork + 0x1C)) + 0xA;
    return 1;
}
