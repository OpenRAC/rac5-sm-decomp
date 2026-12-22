/* RAC5 role
 * Symbol: func_096A38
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
 *   UpdateMatrix by name and then func_090388, accepted as the system matrix
 *   update. The names of the three modes and of the cleared words D_0019D3AC,
 *   D_0019D3A8 and D_0019D3C4 are not known.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x096A38; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x096A38 */
extern void Gum_MatrixMode(int mode) __asm__("MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType");
extern void Gum_StoreMatrix(void *m) __asm__("StoreMatrix__Q34scee3Psp3GumP14ScePspFMatrix4");
extern void Gum_LoadMatrix(float *m) __asm__("LoadMatrix__Q34scee3Psp3GumPC7MATRIX4");
extern void Gum_UpdateMatrix(void) __asm__("UpdateMatrix__Q34scee3Psp3Gumv");

extern int g_AspectRatioID;
extern float D_0019D740[];
extern float *D_0019D748[1];
extern float D_0019D6F0[];
extern float D_0019D6B0[];
extern float D_0019D5F0[];
extern float D_0019D5B0[];
extern float *D_0019D730[1];
extern float *D_0019D734[1];
extern unsigned char D_0019D738;
extern int D_001C3920;
extern char D_00266DE0[];
extern int D_0019D3AC;
extern int D_0019D3A8;
extern int D_0019D3C4;
extern void func_090388(void);

void func_096A38(unsigned int mode, float *offset)
{
    float x;
    float y;

    D_0019D748[0] = offset ? offset : D_0019D740;
    Gum_MatrixMode(5);
    if (D_0019D738 == 0) {
        Gum_StoreMatrix(D_00266DE0);
        D_0019D738 = 1;
    }
    if (D_001C3920 != 0x14) {
        switch (mode) {
        case 2:
            D_0019D730[0] = D_0019D5F0;
            D_0019D734[0] = D_0019D5B0;
            break;
        case 1:
            D_0019D730[0] = D_0019D6F0;
            D_0019D734[0] = D_0019D730[0];
            break;
        case 0:
            D_0019D730[0] = D_0019D6B0;
            D_0019D734[0] = D_0019D730[0];
            break;
        }
    }
    if (g_AspectRatioID == 0) {
        x = D_0019D730[0][12];
        y = D_0019D730[0][13];
        D_0019D730[0][12] = x + D_0019D748[0][0];
        D_0019D730[0][13] = D_0019D730[0][13] + D_0019D748[0][1];
        Gum_LoadMatrix(D_0019D730[0]);
        D_0019D730[0][12] = x;
        D_0019D730[0][13] = y;
    } else {
        x = D_0019D734[0][12];
        y = D_0019D734[0][13];
        D_0019D734[0][12] = x + D_0019D748[0][0];
        D_0019D734[0][13] = D_0019D734[0][13] + D_0019D748[0][1];
        Gum_LoadMatrix(D_0019D734[0]);
        D_0019D734[0][12] = x;
        D_0019D734[0][13] = y;
    }
    Gum_UpdateMatrix();
    func_090388();
    D_0019D3AC = 0;
    D_0019D3A8 = 0;
    D_0019D3C4 = 0;
}
