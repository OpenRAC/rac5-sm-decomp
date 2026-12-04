/* LEVEL_16:0x097540 retained candidate.
 * GNU EE trial links 452 bytes with 23 differing words in LEVEL_16.
 * The first difference is the mode branch at +0x74. All five named calls
 * retain their names and sites. Revisit the stage and mode branch layout.
 */
/* LEVEL_16:0x097540. Select and load the HUD projection, applying the
 * viewport offset to the matrix only for the duration of the load.
 */
typedef struct {
    float value[16];
} HudMatrix;

extern float D_001AA0B0[16], D_001AA0F0[16], D_001A9FF0[16], D_001A9FB0[16];
extern HudMatrix D_00275AE0;
extern float *D_001AA130, *D_001AA134;
extern const float D_001AA140[2];
extern const float *D_001AA148;
extern unsigned char D_001AA138;
extern int D_001D04A0, D_001A9DAC, D_001A9DA8, D_001A9DC4;
extern int g_AspectRatioID;

extern void MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(int mode);
extern void StoreMatrix__Q34scee3Psp3GumP14ScePspFMatrix4(HudMatrix *matrix);
extern void LoadMatrix__Q34scee3Psp3GumPC7MATRIX4(const HudMatrix *matrix);
extern void UpdateMatrix__Q34scee3Psp3Gumv(void);
extern void func_090E90(void);

#define MATRIX_FLOAT(matrix, off) (*(float *)((char *)(matrix) + (off)))

void func_097540(int mode, const float *offset)
{
    float y, x;

    D_001AA148 = offset ? offset : D_001AA140;
    MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType(5);

    if (!D_001AA138) {
        StoreMatrix__Q34scee3Psp3GumP14ScePspFMatrix4(&D_00275AE0);
        D_001AA138 = 1;
    }

    if (D_001D04A0 != 20) {
        if (mode == 1) {
            D_001AA130 = D_001AA0F0;
            D_001AA134 = D_001AA0F0;
        } else if (mode == 0) {
            D_001AA130 = D_001AA0B0;
            D_001AA134 = D_001AA0B0;
        } else if (mode == 2) {
            D_001AA130 = D_001A9FF0;
            D_001AA134 = D_001A9FB0;
        }
    }

    if (g_AspectRatioID == 0) {
        x = MATRIX_FLOAT(D_001AA130, 0x30);
        y = MATRIX_FLOAT(D_001AA130, 0x34);
        MATRIX_FLOAT(D_001AA130, 0x30) = x + D_001AA148[0];
        MATRIX_FLOAT(D_001AA130, 0x34) += D_001AA148[1];
        LoadMatrix__Q34scee3Psp3GumPC7MATRIX4((const HudMatrix *)D_001AA130);
        MATRIX_FLOAT(D_001AA130, 0x30) = x;
        MATRIX_FLOAT(D_001AA130, 0x34) = y;
    } else {
        x = MATRIX_FLOAT(D_001AA134, 0x30);
        y = MATRIX_FLOAT(D_001AA134, 0x34);
        MATRIX_FLOAT(D_001AA134, 0x30) = x + D_001AA148[0];
        MATRIX_FLOAT(D_001AA134, 0x34) += D_001AA148[1];
        LoadMatrix__Q34scee3Psp3GumPC7MATRIX4((const HudMatrix *)D_001AA134);
        MATRIX_FLOAT(D_001AA134, 0x30) = x;
        MATRIX_FLOAT(D_001AA134, 0x34) = y;
    }
    UpdateMatrix__Q34scee3Psp3Gumv();
    func_090E90();
    D_001A9DAC = 0;
    D_001A9DA8 = 0;
    D_001A9DC4 = 0;
}
