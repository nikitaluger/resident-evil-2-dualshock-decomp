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

extern STATUS g_statusScreenWork;
extern LONG g_fileViewEye[3];
extern LONG g_fileViewTarget[3];
extern UCHAR g_fileSlot[];
extern void setGeomOffset(ULONG x, LONG y);
extern void buildLookAtMatrix(LONG* vp, LONG* vr);
extern void setupFileScreenModel(MODEL_WORK* pOm, ULONG type, ULONG no);
extern void textureMoveAll(MODEL_WORK* pOm, ULONG a, ULONG b, ULONG c);

#define FILE_BOOK_NUM 3
#define FILE_BOOK_FILES 8
#define FILE_BOOK_CENTER_X 114
#define FILE_BOOK_CENTER_Y 70
#define FILE_TAG_NONE 0xFF

/**
 * Lays out the save/load file screen: positions the view, then draws the three
 * book rows and their eight file-slot models, tinting the selected slot
 * differently and drawing a model for every occupied slot.
 */
VOID drawFileBooks(VOID)
{
    register ULONG book;
    register ULONG file;

    book = FILE_BOOK_NUM;
    setGeomOffset(FILE_BOOK_CENTER_X, g_statusScreenWork.Frame_pos_y + FILE_BOOK_CENTER_Y);
    buildLookAtMatrix(g_fileViewEye, g_fileViewTarget);
    g_fileViewEye[1] = 550 - g_statusScreenWork.Goffset_add;
    do
    {
        book--;
        setupFileScreenModel(&g_statusScreenWork.Fmodel[book * 10], 0, book);
        file = FILE_BOOK_FILES;
        do
        {
            file--;
            if (book == g_statusScreenWork.F_sel_book && file == g_statusScreenWork.F_sel_file)
            {
                textureMoveAll(&g_statusScreenWork.Fmodel[book * 10 + file + 1], 0x17, 0, 489);
            }
            else
            {
                textureMoveAll(&g_statusScreenWork.Fmodel[book * 10 + file + 1], 0x17, 0, 490);
            }
            if (g_fileSlot[book * FILE_BOOK_FILES + file] != FILE_TAG_NONE)
            {
                setupFileScreenModel(&g_statusScreenWork.Fmodel[book * 10 + file + 1], 1, file);
            }
        } while (file != 0);
    } while (book != 0);
}
