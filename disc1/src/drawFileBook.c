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
extern LONG gViewPos[3];
extern LONG gViewTarget[3];
extern UCHAR File_tag_bk[];
extern void setGeomOffset(ULONG x, LONG y);
extern void setLookAtViewMatrix(LONG* vp, LONG* vr);
extern void drawFileModel(MODEL_WORK* pOm, ULONG type, ULONG no);
extern void Texture_Move(MODEL_WORK* pOm, ULONG a, ULONG b, ULONG c);

#define FILE_BOOK_NUM 3
#define FILE_BOOK_FILES 8
#define FILE_BOOK_CENTER_X 114
#define FILE_BOOK_CENTER_Y 70
#define FILE_TAG_NONE 0xFF

/**
 * Draws the file-book screen: centers the GTE geometry offset, sets the look-at
 * view matrix and scrolls the eye height with STATUS.Goffset_add. Then, for each
 * of the three books, draws the cover and its eight file cards, using the
 * highlighted texture for the selected file and drawing a card only for files
 * the player has collected.
 */
VOID drawFileBook(VOID)
{
    register ULONG book;
    register ULONG file;

    book = FILE_BOOK_NUM;
    setGeomOffset(FILE_BOOK_CENTER_X, gStatus.Frame_pos_y + FILE_BOOK_CENTER_Y);
    setLookAtViewMatrix(gViewPos, gViewTarget);
    gViewPos[1] = 550 - gStatus.Goffset_add;
    do
    {
        book--;
        drawFileModel(&gStatus.Fmodel[book * 10], 0, book);
        file = FILE_BOOK_FILES;
        do
        {
            file--;
            if (book == gStatus.F_sel_book && file == gStatus.F_sel_file)
            {
                Texture_Move(&gStatus.Fmodel[book * 10 + file + 1], 0x17, 0, 489);
            }
            else
            {
                Texture_Move(&gStatus.Fmodel[book * 10 + file + 1], 0x17, 0, 490);
            }
            if (File_tag_bk[book * FILE_BOOK_FILES + file] != FILE_TAG_NONE)
            {
                drawFileModel(&gStatus.Fmodel[book * 10 + file + 1], 1, file);
            }
        } while (file != 0);
    } while (book != 0);
}
