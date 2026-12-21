/* identical to func_80097494 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
typedef unsigned char u_char;
typedef unsigned short u_short;
typedef struct padPort {
    u_short* idTable; void *actTable; void *combTable; struct padPort* unkC; struct padPort* unk10;
    void (*cmdAckCb)(struct padPort*); int (*cmdDoneCb)(struct padPort*); char unk1C[4]; void *unk20;
    u_char unk24[4]; void *unk28; void *unk2C; void *unk30;
    u_char unk34,unk35,unk36,unk37,unk38,unk39; char unk3A[2]; void *unk3C; void *unk40;
    u_char unk44,unk45,cmdState,unk47,unk48,unk49,unk4A; char unk4B; int unk4C;
    u_char unk50; u_char cmdArgs[2]; u_char cmdMatch; char unk54[3]; u_char unk57[6]; u_char unk5D[6];
    u_char unk63[0x80]; u_char idCount; u_char curExOffs; char unkE5; u_short curExId;
    u_char curId; u_char actCount; u_char combCount; u_char unkEB; u_short unkEC; u_short unkEE;
} padPort;
extern int (*gPadCheckEngine)(padPort*);
void padPortCmdAck(padPort*);
int padPortCmdDone(padPort*);
int padPortBeginCmd(padPort* port, s32 cmdId, s32 cmdParam)
{
    /* Begin a pad-port command exchange: register the ack/done callbacks,
     * store the command arguments, and record whether cmdId matches the
     * port's current expected exchange offset. Returns 1 on success, 0 if
     * the pad engine is busy. */
    pad97494_decl_s3(rtmp);
    pad97494_decl_v1(res);
    u_char expOffs;
    rtmp = cmdId;

    if (gPadCheckEngine(port)) {
        return 0;
    }

    port->cmdState = 1;
    port->cmdAckCb = padPortCmdAck;
    port->cmdDoneCb = padPortCmdDone;
    port->cmdArgs[0] = cmdId;
    port->cmdArgs[1] = cmdParam;
    expOffs = port->curExOffs;
    res = (u_char)rtmp == expOffs;
    port->cmdMatch = res;

    return 1;
}
