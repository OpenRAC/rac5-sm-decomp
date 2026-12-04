/* US boot SYSTEM_ActivateMicrocode.
 * Taken from the retained boot reconstruction, which adapts the accepted
 * LEVEL_01 function to the boot bindings. Match the two scalar globals
 * and the matrix getter argument to the existing boot definitions.
 */
typedef struct {
    unsigned int w[4];
} DLIB_GIFTAG;

extern int cur_MC;
extern int g_CurLoadedScreenMatrix;
extern char db_dlist[];
extern DLIB_GIFTAG g_cntTag;
extern char scissor_giftag_textured[];
extern void *MICROCODE_TABLE[];

extern void *GetMatrix__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(unsigned int type);
extern void dlib_displist_qw__FP13DLIB_DISPLISTiP6QWdatai(void *dl, int a, void *qw, int n);
extern void dlib_displist_mpg__FP13DLIB_DISPLISTP6QWdata(void *dl, void *qw);
extern void dlib_displist_base_offset_mscal__FP13DLIB_DISPLISTiii(void *dl, int a, int b, int c);
extern void SYSTEM_UploadMatrix__F15PS2_MATRIX_SLOTP7MATRIX4(int a, void *m);

int SYSTEM_ActivateMicrocode__F13PS2_MICROCODE(int mc)
{
    char *dl;
    int *list;
    unsigned int *q;
    void *m;

    if (cur_MC != mc) {
        cur_MC = mc;
        dl = db_dlist;
        list = *(int **)(dl + 0x54);
        *(DLIB_GIFTAG *)list[2] = g_cntTag;
        q = (unsigned int *)list[1];
        q[3] = 0x13000000;
        q[1] = 0;
        q[2] = 0;
        q[0] = 0;
        list[1] += 0x10;
        *(unsigned short *)list[2] = 1;
        list[2] = list[1];
        list[1] += 0x10;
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
            dlib_displist_qw__FP13DLIB_DISPLISTiP6QWdatai(*(void **)(dl + 0x54), 3, scissor_giftag_textured, 1);
        }
        dlib_displist_mpg__FP13DLIB_DISPLISTP6QWdata(*(void **)(dl + 0x54), MICROCODE_TABLE[mc]);
        dlib_displist_base_offset_mscal__FP13DLIB_DISPLISTiii(*(void **)(dl + 0x54), 0x3C, 0x18A, 0);
        return 1;
    }
    return 0;
}
