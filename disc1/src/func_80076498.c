typedef unsigned char UCHAR;
typedef unsigned short USHORT;
typedef signed short SHORT;
typedef unsigned int ULONG;
typedef signed int LONG;
typedef void VOID;

typedef struct MODEL_WORK {
    UCHAR pad[0x74];
} MODEL_WORK;

typedef struct STATUS {
    UCHAR pad0[0x11];
    signed char F_sel_book;
    signed char F_sel_file;
    UCHAR pad1[0x2E - 0x13];
    SHORT Goffset_add;
    UCHAR pad2[0x4E - 0x30];
    SHORT Frame_pos_y;
    UCHAR pad3[0x68 - 0x50];
    MODEL_WORK Fmodel[30];
} STATUS;

extern STATUS gStatus;
extern LONG D_800AB1DC[3];
extern LONG D_800AB1E8[3];
extern UCHAR File_tag_bk[];
extern void func_8008DE04(ULONG x, LONG y);
extern void setLookAtViewMatrix(LONG* vp, LONG* vr);
extern void drawFileModel(MODEL_WORK* pOm, ULONG type, ULONG no);
extern void Texture_Move(MODEL_WORK* pOm, ULONG a, ULONG b, ULONG c);

#define FILE_BOOK_NUM 3
#define FILE_BOOK_FILES 8
#define FILE_BOOK_CENTER_X 114
#define FILE_BOOK_CENTER_Y 70
#define FILE_TAG_NONE 0xFF

VOID func_80076498(VOID)
{
    register ULONG no_00;
    register ULONG no;

    no_00 = FILE_BOOK_NUM;
    func_8008DE04(FILE_BOOK_CENTER_X, gStatus.Frame_pos_y + FILE_BOOK_CENTER_Y);
    setLookAtViewMatrix(D_800AB1DC, D_800AB1E8);
    D_800AB1DC[1] = 550 - gStatus.Goffset_add;
    do
    {
        no_00--;
        drawFileModel(&gStatus.Fmodel[no_00 * 10], 0, no_00);
        no = FILE_BOOK_FILES;
        do
        {
            no--;
            if (no_00 == gStatus.F_sel_book && no == gStatus.F_sel_file)
            {
                Texture_Move(&gStatus.Fmodel[no_00 * 10 + no + 1], 0x17, 0, 489);
            }
            else
            {
                Texture_Move(&gStatus.Fmodel[no_00 * 10 + no + 1], 0x17, 0, 490);
            }
            if (File_tag_bk[no_00 * FILE_BOOK_FILES + no] != FILE_TAG_NONE)
            {
                drawFileModel(&gStatus.Fmodel[no_00 * 10 + no + 1], 1, no);
            }
        } while (no != 0);
    } while (no_00 != 0);
}
