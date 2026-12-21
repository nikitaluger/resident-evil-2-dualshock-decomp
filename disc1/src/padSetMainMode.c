typedef unsigned char u_char;
typedef unsigned short u_short;
typedef struct padPort {
    u_short* idTable; void *actTable; void *combTable; struct padPort* unkC; struct padPort* unk10;
    void (*unk14)(struct padPort*); int (*unk18)(struct padPort*); char unk1C[4]; void *unk20;
    u_char unk24[4]; void *unk28; void *unk2C; void *unk30;
    u_char unk34,unk35,unk36,unk37,unk38,unk39; char unk3A[2]; void *unk3C; void *unk40;
    u_char unk44,unk45,unk46,unk47,unk48,unk49,unk4A; char unk4B; int unk4C;
    u_char unk50; u_char unk51[2]; u_char unk53; char unk54[3]; u_char unk57[6]; u_char unk5D[6];
    u_char unk63[0x80]; u_char idCount; u_char curExOffs; char unkE5; u_short curExId;
    u_char curId; u_char actCount; u_char combCount; u_char unkEB; u_short unkEC; u_short unkEE;
} padPort;
extern int (*padIsEngaged)(padPort*);
void padMainModeSend(padPort*);
int padMainModeRecv(padPort*);
/**
 * PSY-Q libpad _padSetMainMode: when the pad engine is idle, arms the port with its command
 * send/receive handlers, stores the requested main mode and offset, and records whether the requested
 * mode already equals the port's current mode. Returns 1 when armed, 0 when the engine was busy.
 */
int padSetMainMode(padPort* port, s32 mode, s32 offs)
{
    pad97494_decl_s3(rtmp);
    pad97494_decl_v1(res);
    u_char cur;
    rtmp = mode;

    if (padIsEngaged(port)) {
        return 0;
    }

    port->unk46 = 1;
    port->unk14 = padMainModeSend;
    port->unk18 = padMainModeRecv;
    port->unk51[0] = mode;
    port->unk51[1] = offs;
    cur = port->curExOffs;
    res = (u_char)rtmp == cur;
    port->unk53 = res;

    return 1;
}
