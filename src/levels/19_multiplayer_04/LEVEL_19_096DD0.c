/* RAC5 role
 * Symbol: func_096DD0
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
 *   UpdateMatrix by name and then func_090720, accepted as the system matrix
 *   update. The names of the three modes and of the cleared words D_001AAF2C,
 *   D_001AAF28 and D_001AAF44 are not known.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x096DD0; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x096DD0 */
extern void Gum_MatrixMode(int mode) __asm__("MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType");
extern void Gum_StoreMatrix(void *m) __asm__("StoreMatrix__Q34scee3Psp3GumP14ScePspFMatrix4");
extern void Gum_LoadMatrix(float *m) __asm__("LoadMatrix__Q34scee3Psp3GumPC7MATRIX4");
extern void Gum_UpdateMatrix(void) __asm__("UpdateMatrix__Q34scee3Psp3Gumv");

extern int g_AspectRatioID;
extern float D_001AB2C0[];
extern float *D_001AB2C8[1];
extern float D_001AB270[];
extern float D_001AB230[];
extern float D_001AB170[];
extern float D_001AB130[];
extern float *D_001AB2B0[1];
extern float *D_001AB2B4[1];
extern unsigned char D_001AB2B8;
extern int D_001D16A0;
extern char D_00275C60[];
extern int D_001AAF2C;
extern int D_001AAF28;
extern int D_001AAF44;
extern void func_090720(void);

void func_096DD0(unsigned int mode, float *offset)
{
    float x;
    float y;

    D_001AB2C8[0] = offset ? offset : D_001AB2C0;
    Gum_MatrixMode(5);
    if (D_001AB2B8 == 0) {
        Gum_StoreMatrix(D_00275C60);
        D_001AB2B8 = 1;
    }
    if (D_001D16A0 != 0x14) {
        switch (mode) {
        case 2:
            D_001AB2B0[0] = D_001AB170;
            D_001AB2B4[0] = D_001AB130;
            break;
        case 1:
            D_001AB2B0[0] = D_001AB270;
            D_001AB2B4[0] = D_001AB2B0[0];
            break;
        case 0:
            D_001AB2B0[0] = D_001AB230;
            D_001AB2B4[0] = D_001AB2B0[0];
            break;
        }
    }
    if (g_AspectRatioID == 0) {
        x = D_001AB2B0[0][12];
        y = D_001AB2B0[0][13];
        D_001AB2B0[0][12] = x + D_001AB2C8[0][0];
        D_001AB2B0[0][13] = D_001AB2B0[0][13] + D_001AB2C8[0][1];
        Gum_LoadMatrix(D_001AB2B0[0]);
        D_001AB2B0[0][12] = x;
        D_001AB2B0[0][13] = y;
    } else {
        x = D_001AB2B4[0][12];
        y = D_001AB2B4[0][13];
        D_001AB2B4[0][12] = x + D_001AB2C8[0][0];
        D_001AB2B4[0][13] = D_001AB2B4[0][13] + D_001AB2C8[0][1];
        Gum_LoadMatrix(D_001AB2B4[0]);
        D_001AB2B4[0][12] = x;
        D_001AB2B4[0][13] = y;
    }
    Gum_UpdateMatrix();
    func_090720();
    D_001AAF2C = 0;
    D_001AAF28 = 0;
    D_001AAF44 = 0;
}
