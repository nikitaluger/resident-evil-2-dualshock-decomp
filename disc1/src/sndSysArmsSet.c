void Snd_vab_close(s32, s32);
s16 SsVabOpenHeadSticky(s32, s16, s32);
s16 vabWaitTransferComplete(s16);
s32 CdRead(u16, s32, s32, void *);
s32 Cd_read_s(u16, s32, s32, s8, void *);
void Pl_set_packet(void);
void TaskSleep(s32);
void SpuSetTransferMode(s32);
void SsVabClose(s8);
extern s32 D_80011578;
extern s32 D_80011590;
extern u16 gArmsVabFileNo[];
extern u16 gArmsVbdFileNo[];
extern s8 gArmsVabId[];
extern u8 * volatile pVab_data;
extern s32 Snd_cd_on;
extern u8 D_801FA9F8[];

typedef struct {
    u8 pad0[0xC];
    s32 fsize;
    u8 pad10[2];
    u16 ps;
} VabHdr;

/**
 * Loads the player's arms sound bank (VAB) from CD for the given arms type: opens the VAB header,
 * transfers the VBD data, retrying up to 8 times on failure, and holds Snd_cd_on for the duration.
 */
void sndSysArmsSet(u8 arms_type_no) {
    s16 vabId;
    u32 readResult;
    s32 vabOfs;
    u32 vbSize;
    u8 *pEdtData;
    VabHdr *pVabHdr;
    s32 retryCount;

    Snd_cd_on = 1;
    retryCount = 0;
retry:
    TaskSleep(1);
    SpuSetTransferMode(0);
    if ((s8) gArmsVabId[0] != -1) {
        SsVabClose((s8) gArmsVabId[0]);
        gArmsVabId[0] = -1;
    }
    pEdtData = (u8 *) 0x801FAA00;
    vabOfs = *(s32 *) (CdRead(gArmsVabFileNo[arms_type_no], (s32) pEdtData, 1, &D_80011578) + 0x801FA9F8);
    pVab_data = (u8 *) (pEdtData + vabOfs);
    pVabHdr = (VabHdr *) pVab_data;
    vbSize = pVabHdr->fsize;
    vbSize -= 0xA10 + ((u32) pVabHdr->ps << 9);
    vbSize &= 0xFFFFFFF0;
    if (36000 < vbSize) {
        vbSize = 0x96;
        do {
            TaskSleep(1);
            vbSize--;
        } while (vbSize != 0);
        return;
    }
    do {
        TaskSleep(1);
        vabId = vabWaitTransferComplete(0);
    } while (vabId == 0);
    vabId = SsVabOpenHeadSticky((s32) pVab_data, 1, 0xB7A0);
    gArmsVabId[0] = (s8) vabId;
    if ((s32) (s8) gArmsVabId[0] == -1) {
        retryCount++;
        Snd_vab_close(1, 0);
        if (retryCount == 8) {
            TaskSleep(1);
            return;
        }
        goto retry;
    }
    retryCount = 0;
    readResult = Cd_read_s(gArmsVbdFileNo[arms_type_no], 0, 0x801BFA14, (s8) gArmsVabId[0], &D_80011590);
    if (readResult != 0xFFFFFFFF) {
        Pl_set_packet();
        TaskSleep(1);
        Snd_cd_on = 0;
        return;
    }
    goto retry;
}
