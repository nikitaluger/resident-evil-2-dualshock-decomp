typedef unsigned char u_char;
typedef unsigned short u_short;
typedef struct { u_char func; u_char sub; u_char size; u_char curr; u_char sign; } padPort_act;
typedef struct { u_char count; u_char* list; } padPort_comb;
typedef struct padPort {
    u_short* idTable;
    padPort_act* actTable;
    padPort_comb* combTable;
    struct padPort* unkC;
    struct padPort* unk10;
    void (*unk14)(struct padPort*);
    int (*unk18)(struct padPort*);
    char unk1C[0x4];
    u_char* unk20;
    u_char unk24[4];
    u_char* unk28;
    u_char* unk2C;
    u_char* unk30;
    u_char unk34;
    u_char unk35;
    u_char unk36;
    u_char unk37;
    u_char unk38;
    u_char unk39;
    char unk3A[2];
    u_char* unk3C;
    u_char* unk40;
    u_char unk44;
    u_char unk45;
    u_char unk46;
    u_char unk47;
    u_char unk48;
    u_char unk49;
    u_char unk4A;
    char unk4B;
    int unk4C;
    u_char unk50;
    u_char unk51[2];
    u_char unk53;
    char unk54[3];
    u_char unk57[6];
    u_char unk5D[6];
    u_char unk63[0x80];
    u_char idCount;
    u_char curExOffs;
    char unkE5;
    u_short curExId;
    u_char curId;
    u_char actCount;
    u_char combCount;
    u_char unkEB;
    u_short unkEC;
    u_short unkEE;
} padPort;
extern int (*padIsEngaged)(padPort*);
extern void padActDispatchRequest(padPort*);
extern int padParseConfigBlock(padPort*);
#define _padFuncChkEng padIsEngaged
/**
 * Initialises a pad port from a configuration block.
 *
 * Gives up (returns 0) when the block is missing, the port already has action
 * tables, or the pad engine reports itself engaged. Otherwise it carves the
 * id, action and combo tables out of the block on 4-byte boundaries, installs
 * the default callbacks, records the config size and returns 1.
 */
int padLoadActInfo(padPort* port, u_char* buf)
{
    int idTableAddr;
    int actTableAddr;
    if (buf == NULL || port->actTable != NULL || _padFuncChkEng(port)) {
        return 0;
    }
    port->unk49 = 4;
    idTableAddr = (((int)buf + 3) >> 2) << 2;
    port->idTable = (u_short*)idTableAddr;
    port->unk46 = 1;
    port->unk14 = padActDispatchRequest;
    port->unk18 = padParseConfigBlock;
    port->unk47 = 0;
    actTableAddr = idTableAddr + (port->idCount + 1) / 2 * 4;
    port->actTable = (padPort_act*)actTableAddr;
    port->combTable = (padPort_comb*)(actTableAddr + ((port->actCount * sizeof(padPort_act) + 3) & ~3));
    return 1;
}
