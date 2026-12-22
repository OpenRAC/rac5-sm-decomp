/* RAC5 role
 * Symbol: func_081C38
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
 *   UpdateMatrix by name and then func_07B588, accepted as the system matrix
 *   update. The names of the three modes and of the cleared words D_0010C48C,
 *   D_0010C488 and D_0010C4A4 are not known.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x081C38; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x081C38 */
extern void Gum_MatrixMode(int mode) __asm__("MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType");
extern void Gum_StoreMatrix(void *m) __asm__("StoreMatrix__Q34scee3Psp3GumP14ScePspFMatrix4");
extern void Gum_LoadMatrix(float *m) __asm__("LoadMatrix__Q34scee3Psp3GumPC7MATRIX4");
extern void Gum_UpdateMatrix(void) __asm__("UpdateMatrix__Q34scee3Psp3Gumv");

extern int g_AspectRatioID;
extern float D_0010C820[];
extern float *D_0010C828[1];
extern float D_0010C7D0[];
extern float D_0010C790[];
extern float D_0010C6D0[];
extern float D_0010C690[];
extern float *D_0010C810[1];
extern float *D_0010C814[1];
extern unsigned char D_0010C818;
extern int D_00131510;
extern char D_00199320[];
extern int D_0010C48C;
extern int D_0010C488;
extern int D_0010C4A4;
extern void func_07B588(void);

void func_081C38(unsigned int mode, float *offset)
{
    float x;
    float y;

    D_0010C828[0] = offset ? offset : D_0010C820;
    Gum_MatrixMode(5);
    if (D_0010C818 == 0) {
        Gum_StoreMatrix(D_00199320);
        D_0010C818 = 1;
    }
    if (D_00131510 != 0x14) {
        switch (mode) {
        case 2:
            D_0010C810[0] = D_0010C6D0;
            D_0010C814[0] = D_0010C690;
            break;
        case 1:
            D_0010C810[0] = D_0010C7D0;
            D_0010C814[0] = D_0010C810[0];
            break;
        case 0:
            D_0010C810[0] = D_0010C790;
            D_0010C814[0] = D_0010C810[0];
            break;
        }
    }
    if (g_AspectRatioID == 0) {
        x = D_0010C810[0][12];
        y = D_0010C810[0][13];
        D_0010C810[0][12] = x + D_0010C828[0][0];
        D_0010C810[0][13] = D_0010C810[0][13] + D_0010C828[0][1];
        Gum_LoadMatrix(D_0010C810[0]);
        D_0010C810[0][12] = x;
        D_0010C810[0][13] = y;
    } else {
        x = D_0010C814[0][12];
        y = D_0010C814[0][13];
        D_0010C814[0][12] = x + D_0010C828[0][0];
        D_0010C814[0][13] = D_0010C814[0][13] + D_0010C828[0][1];
        Gum_LoadMatrix(D_0010C814[0]);
        D_0010C814[0][12] = x;
        D_0010C814[0][13] = y;
    }
    Gum_UpdateMatrix();
    func_07B588();
    D_0010C48C = 0;
    D_0010C488 = 0;
    D_0010C4A4 = 0;
}
