/* identical to func_80097494 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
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
extern int (*D_800C3974)(padPort*);
void func_800974E4(padPort*);
int func_80097538(padPort*);
int func_8009744C(padPort* port, s32 arg1, s32 arg2)
{
    pad97494_decl_s3(rtmp);
    pad97494_decl_v1(res);
    u_char cur;
    rtmp = arg1;

    if (D_800C3974(port)) {
        return 0;
    }

    port->unk46 = 1;
    port->unk14 = func_800974E4;
    port->unk18 = func_80097538;
    port->unk51[0] = arg1;
    port->unk51[1] = arg2;
    cur = port->curExOffs;
    res = (u_char)rtmp == cur;
    port->unk53 = res;

    return 1;
}
