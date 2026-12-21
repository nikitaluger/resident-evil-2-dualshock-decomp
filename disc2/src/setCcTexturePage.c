typedef struct {
    short x;
    short y;
    short w;
    short h;
} RECT;

typedef struct {
    unsigned char pad0;
    unsigned char Cc_cnt;
    unsigned char Cc_wait;
    unsigned char Cc_num;
    unsigned short Cc_pos_x;
    unsigned short Cc_pos_y;
    unsigned char pad8[0x30];
    RECT Cc_dr_rect[2];
    void *pOm;
} CC_PARTS_WORK;

typedef struct {
    CC_PARTS_WORK Cc_parts[30];
    unsigned char pad[3];
    unsigned char Ctex_old;
} CC_WORK;

typedef struct {
    unsigned char pad[0x104];
    unsigned char Tpage;
} OBJ_MODEL_WORK;

extern CC_WORK g_ccWork;
#define D_800D6C48 g_ccWork

/**
 * Updates a CC sprite part's texture page when the model texture page changes, resetting its frame
 * timing and source rectangle for the new page.
 */
void setCcTexturePage(unsigned int partIndex, CC_PARTS_WORK *partWork) {
    unsigned int i;
    OBJ_MODEL_WORK *model;
    CC_PARTS_WORK *part;
    RECT *rect;

    model = (OBJ_MODEL_WORK *) partWork->pOm;
    if (D_800D6C48.Ctex_old == model->Tpage) {
        return;
    }
    part = &D_800D6C48.Cc_parts[partIndex];
    D_800D6C48.Ctex_old = model->Tpage;
    part->Cc_num++;
    part->Cc_cnt = part->Cc_wait;
    part->Cc_pos_x = (unsigned short) ((model->Tpage & 0xF) << 6);
    part->Cc_pos_y = (unsigned short) ((model->Tpage >> 4) << 8);
    for (i = 0; i < 2; i++) {
        rect = &part->Cc_dr_rect[i];
        rect->w = 0x20;
        rect->h = 0x40;
    }
}
