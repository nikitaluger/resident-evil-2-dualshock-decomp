typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
} SCE_TASK;

typedef struct {
    unsigned char Id;
    unsigned char Type;
    unsigned char pad2[0xA];
    short Data[4];
    short W;
} SCE_AOT;

extern SCE_AOT *Sce_aot[];

/* Reads scene command data into an AOT entry: copies the ID/type/flags and the three short data words (or W for four-point entries), then advances the command cursor by 10 bytes. */ int setupSceAotEntryFromCmd(SCE_TASK *pSce) {
    unsigned int aotType;
    unsigned int w1;
    unsigned int w2;
    short *dstShorts;
    SCE_AOT *aotEntry;
    unsigned char *cmdData;

    cmdData = pSce->Data;
    aotEntry = Sce_aot[(signed char) cmdData[1]];
    aotType = aotEntry->Type;
    aotEntry->Id = cmdData[2];
    aotEntry->Type = cmdData[3] | (aotType & 0x80);
    if (aotType & 0x80) {
        dstShorts = &aotEntry->W;
    } else {
        dstShorts = aotEntry->Data;
    }
    aotType = *(short *) (cmdData + 4);
    w1 = *(short *) (cmdData + 6);
    w2 = *(short *) (cmdData + 8);
    dstShorts[1] = w1;
    dstShorts[0] = aotType;
    dstShorts[2] = w2;
    pSce->Data = cmdData + 10;
    return 1;
}
