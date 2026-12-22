/* identical to func_8003027C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct Work3027C {
    u8 pad00[0x5C8C];
    u8 Mess_flg;
    u8 Mess_r_no0;
    u8 Mess_type;
    u8 Mess_item;
    u8 Mess_wait;
    s8 Mess_time;
    u8 Mcol_init;
    u8 Mcol_next;
    u8 *Mess_top;
    u8 *Mess_end;
    u8 *Mess_svp;
    u16 Mess_pos_x;
    u16 Mess_pos_y;
    u16 Pos_x_def;
    u16 Pos_y_def;
    u16 Mess_attr;
    s8 Timer;
    u8 dummy0;
    u32 Stop_keep;
    u32 Stop_data;
} Work3027C;

extern u8 gStatusScreenBgFlag;
extern s32 gGameStatusFlag[];
extern s32 gSysFlags;
extern s32 gKeyHeld;
extern s32 gKeyTrigger;
extern s32 gSysFlag;
extern s32 D_80010A1C[];
extern u8 gMessBranchTblMode1[];
extern u8 gBranchTblMode0[];

s32 drawMojiText();
u8 *getItemNameText(u32 Item_id);
void updateBranchMessage(Work3027C *pMoji, void *pBtbl, u32 Flg, u32 Mode);
void renderMessageGlyphs(Work3027C *pMoji);

/**
 * Advances the on-screen message state machine, consuming text/control codes, handling waits/prompts,
 * and rendering the current message.
 */
void UpdateMessageState(Work3027C *pMoji) {
    register u32 Item_id;
    register u32 Vloop_ck;
    register u8 *pMess_end;
    register u32 Loop_ctr;
    register u32 D0;
    u32 resume_time;
    u32 resume_color;

    Vloop_ck = (gStatusScreenBgFlag == 0);
    pMess_end = pMoji->Mess_end;

    switch (pMoji->Mess_r_no0) {
    case 0:
        pMoji->Mess_r_no0 = 1;
        pMoji->Mess_time = 1 << Vloop_ck;
        pMoji->Mess_wait = 1 << Vloop_ck;
        pMess_end = pMoji->Mess_top;
        pMoji->Mcol_init = 0;
        pMoji->Mcol_next = 0;
        gGameStatusFlag[0] &= ~0x40;
        gSysFlags |= pMoji->Stop_data;
        /* fall through */
    case 1:
        pMoji->Mess_time--;
        Loop_ctr = 1;
        if (pMoji->Mess_type && (gKeyHeld & 0x3000)) {
            pMoji->Mess_time -= 3;
            if (pMoji->Mess_time > 0) {
                break;
            }
            switch (pMoji->Mess_wait) {
            case 0:
            case 1:
                Loop_ctr = 4;
                break;
            case 2:
                Loop_ctr = 2;
                break;
            case 3:
                Loop_ctr = 2;
                break;
            default:
                Loop_ctr = 1;
                break;
            }
        }
        if (pMoji->Mess_time > 0) {
            break;
        }

        do {
            for (; *pMess_end == 0 || *pMess_end >= 0xEE;) {
                switch (*pMess_end) {
                case 0xFE:
                    pMess_end++;
                    if (*pMess_end) {
                        goto mess_finish_timed;
                    }
                    pMoji->Mess_r_no0 = 5;
                    goto mess_render;
                case 0xFD:
                    pMess_end++;
                    if (*pMess_end) {
                        pMoji->Mess_r_no0 = 3;
                        pMoji->Mess_time = *pMess_end << Vloop_ck;
                    } else {
                        pMoji->Mess_r_no0 = 2;
                    }
                    pMess_end++;
                    goto mess_render;
                case 0xFB:
                    pMoji->Mess_r_no0 = 4;
                    pMoji->Timer = 8 << Vloop_ck;
                    goto mess_render;
                case 0xFA:
                    pMess_end++;
                    if (*pMess_end == 0) {
                        pMess_end++;
                        while (*pMess_end != 0xFA) {
                            switch (*pMess_end) {
                            case 0xEE:
                            case 0xEF:
                            case 0xF0:
                            case 0xF8:
                            case 0xF9:
                                pMess_end++;
                            }
                            pMess_end++;
                        }
                        pMess_end++;
                    }
                    if (*pMess_end < 2) {
                        pMoji->Mess_wait = 1 << Vloop_ck;
                    } else {
                        pMoji->Mess_wait = (*pMess_end >> 1) << Vloop_ck;
                    }
                case 0xF5:
                case 0xFC:
                case 0:
                    pMess_end++;
                    break;
                case 0xF9:
                    pMess_end++;
                    pMoji->Mcol_next = *pMess_end;
                    pMess_end++;
                    break;
                case 0xF8:
                    pMoji->Mess_svp = pMess_end;
                    Item_id = pMess_end[1];
                    if (Item_id == 0) {
                        Item_id = pMoji->Mess_item;
                    }
                    pMess_end = getItemNameText(Item_id);
                    break;
                case 0xF7:
                    pMess_end = pMoji->Mess_svp + 2;
                    break;
                case 0xEE:
                case 0xEF:
                case 0xF0:
                    pMess_end++;
                    goto mess_end_inc;
                }
            }
        mess_end_inc:
            if (*pMess_end) {
                pMoji->Mess_flg |= 0x40;
            }
            pMess_end++;
            if (pMoji->Mess_flg & 0x40) {
                Loop_ctr--;
            }
        } while (Loop_ctr);

        pMoji->Mess_time = pMoji->Mess_wait;
        break;
    case 2:
        if (gKeyTrigger & 0x1000) {
            gKeyHeld = 0xFFFF;
            do {
                pMoji->Mess_r_no0 = 1;
            } while (0);

            resume_time = 1 << Vloop_ck;
            resume_color = pMoji->Mcol_next;
            pMoji->Mess_top = pMess_end;
            goto mess_resume_store;
        } else {
            pMoji->Mess_time--;
            if (pMoji->Mess_time & (0x18 << Vloop_ck)) {
                if (pMoji->Mess_attr & 0x400) {
                    drawMojiText(0x6B, pMoji->Pos_y_def + 0x2A, 0, 3, (s32)D_80010A1C, 0);
                } else {
                    drawMojiText(0x99, pMoji->Pos_y_def + 0x1C, 0, 3, (s32)D_80010A1C, 0);
                }
            }
        }
        break;
    case 3:
        pMoji->Mess_time--;
        if (pMoji->Mess_time == 0) {
            do {
                pMoji->Mess_r_no0 = 1;
            } while (0);

            resume_time = pMoji->Mess_wait;
            resume_color = pMoji->Mcol_next;
            do {
                pMoji->Mess_top = pMess_end;
            } while (0);
            resume_time <<= Vloop_ck;
        mess_resume_store:
            pMoji->Mess_time = resume_time;
            pMoji->Mcol_init = resume_color;
        }
        break;
    case 4:
        D0 = pMess_end[1];
        if ((gSysFlag & 0x840) == 0x40) {
            updateBranchMessage(pMoji, gMessBranchTblMode1 + (D0 & 0xF) * 6, D0, 1);
        } else {
            updateBranchMessage(pMoji, gBranchTblMode0 + (D0 & 0xF) * 6, D0, 0);
        }
        break;
    case 5:
        if (gKeyTrigger & 0x3000) {
            gKeyHeld = 0xFFFF;
            pMoji->Mess_flg &= ~0x80;
            gSysFlags = pMoji->Stop_keep;
            return;
        }
        break;
    case 6:
        pMoji->Mess_time--;
        if (pMoji->Mess_time == 0) {
            pMoji->Mess_flg &= ~0x80;
            gSysFlags = pMoji->Stop_keep;
            return;
        }
        break;
    mess_finish_timed:
        pMoji->Mess_r_no0 = 6;
        pMoji->Mess_time = *pMess_end << Vloop_ck;
    }
mess_render:
    pMoji->Mess_end = pMess_end;
    renderMessageGlyphs(pMoji);
    return;
}
