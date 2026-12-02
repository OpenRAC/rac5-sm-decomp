/* US boot SYSTEM_ActivateMicrocode.
 * Derived from the retained boot reconstruction, which adapted the accepted
 * LEVEL_01 function using the original boot bindings. Reuses the display-list
 * prefix and scalar declarations from SYSTEM_UpdateMatricies.
 */
typedef struct { float m[16]; } MATRIX4;
typedef struct {
    unsigned int w[4];
} DLIB_GIFTAG;

typedef struct {
    char pad0[4];
    unsigned int *cur;
    unsigned int *begin;
} DLIB_DISPLIST;

typedef struct {
    char pad[0x54];
    DLIB_DISPLIST *current;
} DLIB_DISPLIST_DB;

extern int cur_MC;
extern int g_CurLoadedScreenMatrix;
extern DLIB_DISPLIST_DB db_dlist;
extern DLIB_GIFTAG g_cntTag;
extern char scissor_giftag_textured[];
extern void *MICROCODE_TABLE[];

extern void *GetMatrix__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(unsigned int type);
extern void dlib_displist_qw__FP13DLIB_DISPLISTiP6QWdatai(void *dl, int a, void *qw, int n);
extern void dlib_displist_mpg__FP13DLIB_DISPLISTP6QWdata(void *dl, void *qw);
extern void dlib_displist_base_offset_mscal__FP13DLIB_DISPLISTiii(void *dl, int a, int b, int c);
extern void SYSTEM_UploadMatrix__F15PS2_MATRIX_SLOTP7MATRIX4(int a, MATRIX4 *m);

int SYSTEM_ActivateMicrocode__F13PS2_MICROCODE(int mc)
{
    DLIB_DISPLIST_DB *dl;
    DLIB_DISPLIST *list;
    unsigned int *q;
    MATRIX4 *m;

    if (cur_MC != mc) {
        cur_MC = mc;
        dl = &db_dlist;
        list = dl->current;
        *(DLIB_GIFTAG *)list->begin = g_cntTag;
        q = list->cur;
        q[3] = 0x13000000;
        q[1] = 0;
        q[2] = 0;
        q[0] = 0;
        list->cur += 4;
        *(unsigned short *)list->begin = 1;
        list->begin = list->cur;
        list->cur += 4;
        if (cur_MC == 0 || cur_MC == 0xB) {
            m = GetMatrix__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(5);
            if (m != 0) {
                g_CurLoadedScreenMatrix = 5;
                SYSTEM_UploadMatrix__F15PS2_MATRIX_SLOTP7MATRIX4(4, m);
            }
        } else {
            m = GetMatrix__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(4);
            if (m != 0) {
                g_CurLoadedScreenMatrix = 4;
                SYSTEM_UploadMatrix__F15PS2_MATRIX_SLOTP7MATRIX4(4, m);
            }
        }
        if (cur_MC == 3 || cur_MC == 5 || cur_MC == 6 || cur_MC == 0xC || cur_MC == 0x16 || cur_MC == 0x14 || cur_MC == 0x15) {
            dlib_displist_qw__FP13DLIB_DISPLISTiP6QWdatai(dl->current, 3, scissor_giftag_textured, 1);
        }
        dlib_displist_mpg__FP13DLIB_DISPLISTP6QWdata(dl->current, MICROCODE_TABLE[mc]);
        dlib_displist_base_offset_mscal__FP13DLIB_DISPLISTiii(dl->current, 0x3C, 0x18A, 0);
        return 1;
    }
    return 0;
}
