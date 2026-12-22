/* RAC5 role
 * Symbol: func_097540
 * Name: LoadShiftedProjection
 * Kind: descriptive
 * Subsystem: Graphics / Projection
 * Confidence: medium
 * Behavior: Selects one or two matrices for the requested mode, using the
 *   default offset pair when none is given. It saves the previous matrix of
 *   the selected matrix stack once, adds the offset pair to the translation of
 *   the matrix chosen for the current aspect ratio, loads it, restores the
 *   original translation, refreshes the combined matrices and clears three
 *   state words.
 * Evidence: The code calls MatrixMode, StoreMatrix, LoadMatrix and
 *   UpdateMatrix by name and then func_090E90, accepted as the system matrix
 *   update. The names of the three modes and of the cleared words D_001A9DAC,
 *   D_001A9DA8 and D_001A9DC4 are not known.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x097540; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x097540 */
extern void Gum_MatrixMode(int mode) __asm__("MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType");
extern void Gum_StoreMatrix(void *m) __asm__("StoreMatrix__Q34scee3Psp3GumP14ScePspFMatrix4");
extern void Gum_LoadMatrix(float *m) __asm__("LoadMatrix__Q34scee3Psp3GumPC7MATRIX4");
extern void Gum_UpdateMatrix(void) __asm__("UpdateMatrix__Q34scee3Psp3Gumv");

extern int g_AspectRatioID;
extern float D_001AA140[];
extern float *D_001AA148[1];
extern float D_001AA0F0[];
extern float D_001AA0B0[];
extern float D_001A9FF0[];
extern float D_001A9FB0[];
extern float *D_001AA130[1];
extern float *D_001AA134[1];
extern unsigned char D_001AA138;
extern int D_001D04A0;
extern char D_00275AE0[];
extern int D_001A9DAC;
extern int D_001A9DA8;
extern int D_001A9DC4;
extern void func_090E90(void);

void func_097540(unsigned int mode, float *offset)
{
    float x;
    float y;

    D_001AA148[0] = offset ? offset : D_001AA140;
    Gum_MatrixMode(5);
    if (D_001AA138 == 0) {
        Gum_StoreMatrix(D_00275AE0);
        D_001AA138 = 1;
    }
    if (D_001D04A0 != 0x14) {
        switch (mode) {
        case 2:
            D_001AA130[0] = D_001A9FF0;
            D_001AA134[0] = D_001A9FB0;
            break;
        case 1:
            D_001AA130[0] = D_001AA0F0;
            D_001AA134[0] = D_001AA130[0];
            break;
        case 0:
            D_001AA130[0] = D_001AA0B0;
            D_001AA134[0] = D_001AA130[0];
            break;
        }
    }
    if (g_AspectRatioID == 0) {
        x = D_001AA130[0][12];
        y = D_001AA130[0][13];
        D_001AA130[0][12] = x + D_001AA148[0][0];
        D_001AA130[0][13] = D_001AA130[0][13] + D_001AA148[0][1];
        Gum_LoadMatrix(D_001AA130[0]);
        D_001AA130[0][12] = x;
        D_001AA130[0][13] = y;
    } else {
        x = D_001AA134[0][12];
        y = D_001AA134[0][13];
        D_001AA134[0][12] = x + D_001AA148[0][0];
        D_001AA134[0][13] = D_001AA134[0][13] + D_001AA148[0][1];
        Gum_LoadMatrix(D_001AA134[0]);
        D_001AA134[0][12] = x;
        D_001AA134[0][13] = y;
    }
    Gum_UpdateMatrix();
    func_090E90();
    D_001A9DAC = 0;
    D_001A9DA8 = 0;
    D_001A9DC4 = 0;
}
