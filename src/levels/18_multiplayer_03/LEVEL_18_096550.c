/* RAC5 role
 * Symbol: func_096550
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
 *   UpdateMatrix by name and then func_08FEA0, accepted as the system matrix
 *   update. The names of the three modes and of the cleared words D_001AB22C,
 *   D_001AB228 and D_001AB244 are not known.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x096550; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x096550 */
extern void Gum_MatrixMode(int mode) __asm__("MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType");
extern void Gum_StoreMatrix(void *m) __asm__("StoreMatrix__Q34scee3Psp3GumP14ScePspFMatrix4");
extern void Gum_LoadMatrix(float *m) __asm__("LoadMatrix__Q34scee3Psp3GumPC7MATRIX4");
extern void Gum_UpdateMatrix(void) __asm__("UpdateMatrix__Q34scee3Psp3Gumv");

extern int g_AspectRatioID;
extern float D_001AB5C0[];
extern float *D_001AB5C8[1];
extern float D_001AB570[];
extern float D_001AB530[];
extern float D_001AB470[];
extern float D_001AB430[];
extern float *D_001AB5B0[1];
extern float *D_001AB5B4[1];
extern unsigned char D_001AB5B8;
extern int D_001D1A20;
extern char D_00275E60[];
extern int D_001AB22C;
extern int D_001AB228;
extern int D_001AB244;
extern void func_08FEA0(void);

void func_096550(unsigned int mode, float *offset)
{
    float x;
    float y;

    D_001AB5C8[0] = offset ? offset : D_001AB5C0;
    Gum_MatrixMode(5);
    if (D_001AB5B8 == 0) {
        Gum_StoreMatrix(D_00275E60);
        D_001AB5B8 = 1;
    }
    if (D_001D1A20 != 0x14) {
        switch (mode) {
        case 2:
            D_001AB5B0[0] = D_001AB470;
            D_001AB5B4[0] = D_001AB430;
            break;
        case 1:
            D_001AB5B0[0] = D_001AB570;
            D_001AB5B4[0] = D_001AB5B0[0];
            break;
        case 0:
            D_001AB5B0[0] = D_001AB530;
            D_001AB5B4[0] = D_001AB5B0[0];
            break;
        }
    }
    if (g_AspectRatioID == 0) {
        x = D_001AB5B0[0][12];
        y = D_001AB5B0[0][13];
        D_001AB5B0[0][12] = x + D_001AB5C8[0][0];
        D_001AB5B0[0][13] = D_001AB5B0[0][13] + D_001AB5C8[0][1];
        Gum_LoadMatrix(D_001AB5B0[0]);
        D_001AB5B0[0][12] = x;
        D_001AB5B0[0][13] = y;
    } else {
        x = D_001AB5B4[0][12];
        y = D_001AB5B4[0][13];
        D_001AB5B4[0][12] = x + D_001AB5C8[0][0];
        D_001AB5B4[0][13] = D_001AB5B4[0][13] + D_001AB5C8[0][1];
        Gum_LoadMatrix(D_001AB5B4[0]);
        D_001AB5B4[0][12] = x;
        D_001AB5B4[0][13] = y;
    }
    Gum_UpdateMatrix();
    func_08FEA0();
    D_001AB22C = 0;
    D_001AB228 = 0;
    D_001AB244 = 0;
}
