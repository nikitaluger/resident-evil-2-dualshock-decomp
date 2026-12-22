typedef struct P8007274C {
    u8 f00;
    u8 f01;
    u8 f02;
    u8 f03;
    u8 pad04[0xD];
    s8 f11;
    s8 f12;
    u8 f13;
    u8 pad14[1];
    u8 f15;
    u8 pad16[0x12];
    u8 f28;
    u8 f29;
    u8 pad2A[0x32];
    u16 f5C;
} P8007274C;

typedef struct T800AA144 {
    u16 f0;
    u16 f2;
} T800AA144;

extern P8007274C gStatus;
extern u8 gGame;
extern u8 gStatus_Sub_rtn1;
extern s32 gSystemFlg;
extern u16 gTimVramXCursor;
extern u8 gMessageFlags;
extern u8 *gAotRecordPtr;
extern u8 Save_stage_no[];
extern u8 File_tag_bk[];
extern T800AA144 File_data[];
extern u8 gFileScrollStepTbl[];
extern u8 D_800A9CE7[];
extern u8 D_800D0348[];

s32 getCdAsyncSlotStatus(s32 arg0);
void setFlagBit(s32 arg0, u32 arg1);
void St_disp_file2(void);
void mojiSetMessage(u32 arg0, u32 arg1, u32 arg2, u32 arg3);
void stageSoundEffect(u32 arg0, u32 arg1);
void setCdAsyncSlotEntry(u32 arg0, void *arg1);
void Mapping_tim(void *arg0);
void espKill(u32 arg0, u32 arg1, void *arg2);
void fileMojiLoad(void);

/**
 * Per-frame handler for the file window: processes pad input to change the selected entry or page,
 * animates the page slide and reloads the page TIM, and on close writes the entry's id and flags into
 * the save data and clears its object slot. Draws the window through St_disp_file2.
 */
void fileScreenMain(void) {
    P8007274C *st;
    u8 *g;
    u8 *entry;
    u8 *hdr;
    u8 *base;
    u32 pageMax;
    u8 oldStep;
    u32 step;
    u8 objIdx;
    u8 entryFlags;
    u8 scrollStep;
    u32 f5cv;
    u32 st408;

    g = &gGame;
    st = &gStatus;
    switch (gStatus_Sub_rtn1) {
    case 0:
        pageMax = File_data[File_tag_bk[st->f11 * 8 + st->f12]].f0;
        if (st->f29 != 0) {
            if (st->f28 < 0xA) {
                st->f29 = 0;
            }
            st->f28 = st->f28 - 2;
        } else {
            if (st->f28 >= 0x51) {
                st->f29 = 1;
            }
            st->f28 = st->f28 + 2;
        }
        if ((*(u32 *)(g + 0x2128) & 0x2000) != 0) {
            st->f02 = 6;
            mojiSetMessage(0xAF0010, 0xE400, 10, 0);
            stageSoundEffect(0x4050000, 0);
            goto end724;
        }
        if (gSystemFlg >= 0) {
            goto end724;
        }
        if ((*(u16 *)(g + 0x211C) & 0xA000) == 0) {
            goto end724;
        }
        if ((*(u16 *)(g + 0x211C) & 0x2000) != 0) {
            if (st->f13 < pageMax) {
                st->f13 = st->f13 + 1;
                st->f02 = 2;
                goto shared408;
            }
            st->f02 = 1;
            stageSoundEffect(0x4040000, 0);
        }
        if ((*(u16 *)(g + 0x211C) & 0x8000) != 0) {
            if (st->f13 != 0) {
                st->f13 = st->f13 - 1;
                st->f02 = 4;
            } else {
                goto end724;
            }
        } else {
            goto end724;
        }
    shared408:
        stageSoundEffect(0x4080000, 0);
        st->f15 = 1;
        setCdAsyncSlotEntry(2, (void *)fileMojiLoad);
        goto end724;
    case 1:
        if (gSystemFlg < 0) {
            if ((*(u16 *)(g + 0x211C) & 0x8000) != 0) {
                st->f02 = 0;
                st->f29 = 0;
                st->f28 = 2;
            }
        }
        if ((*(u32 *)(g + 0x2128) & 0x3000) != 0) {
            st->f02 = 6;
            mojiSetMessage(0xAF0010, 0xE400, 10, 0);
            stageSoundEffect(0x4060000, 0);
        }
        goto end724;
    case 2:
    case 3:
        oldStep = st->f03;
        step = oldStep + 1;
        st->f03 = step;
        if (oldStep < 0xB) {
            goto less2;
        }
        if (st->f02 != 2) {
            goto reset0;
        }
        if (getCdAsyncSlotStatus(2) != 0) {
            goto fail;
        }
        gTimVramXCursor = 0xA17;
        Mapping_tim((void *)0x801A0000);
        st->f5C = 0x138;
        st->f02 = 3;
        goto reset;
    less2:
        if (st->f02 == 2) {
            scrollStep = gFileScrollStepTbl[step & 0xFF];
        } else {
            scrollStep = *(u8 *)((u8 *)D_800A9CE7 - (step & 0xFF));
        }
        st->f5C = st->f5C - scrollStep;
        goto end724;
    case 4:
    case 5:
        oldStep = st->f03;
        step = oldStep + 1;
        st->f03 = step;
        if (oldStep < 0xB) {
            goto less4;
        }
        if (st->f02 != 4) {
            goto reset0;
        }
        if (getCdAsyncSlotStatus(2) == 0) {
            goto success4;
        }
    fail:
        st->f03 = 0xE;
        goto end724;
    success4:
        gTimVramXCursor = 0xA17;
        Mapping_tim((void *)0x801A0000);
        *(s16 *)&st->f5C = -0x106;
        st->f02 = 5;
        goto reset;
    reset0:
        st->f02 = 0;
    reset:
        st->f03 = 0;
        st->f29 = 0;
        st->f28 = 2;
        goto end724;
    less4:
        if (st->f02 == 4) {
            st->f5C = st->f5C + gFileScrollStepTbl[step & 0xFF];
        } else {
            st->f5C = st->f5C + *(u8 *)((u8 *)D_800A9CE7 - (step & 0xFF));
        }
    end724:
        St_disp_file2();
        return;
    case 6:
        if ((gMessageFlags & 0x80) != 0) {
            return;
        }
        hdr = gAotRecordPtr;
        hdr[0] = 0;
        entry = hdr + ((hdr[1] & 0x80) != 0 ? 0x14 : 0xC);
        base = Save_stage_no;
        *(u16 *)(g + 0x860A) = *(u16 *)entry;
        if (*(s16 *)base >= 4) {
            setFlagBit((s32)(base + 0xC0), *(u16 *)(entry + 4));
        } else {
            setFlagBit((s32)(base + 0xA0), *(u16 *)(entry + 4));
        }
        objIdx = entry[6];
        if (objIdx != 0xFF) {
            base = g + (objIdx * 504) + 0x413C;
            *(s32 *)base = 0;
        }
        entryFlags = entry[7];
        if ((entryFlags & 0x80) != 0) {
            espKill(5, ((entryFlags & 0x60) >> 2) | 7, D_800D0348 + objIdx * 504);
        }
        stageSoundEffect(0x4050000, 0);
        st->f01 = 0;
        return;
    default:
        return;
    }
}
