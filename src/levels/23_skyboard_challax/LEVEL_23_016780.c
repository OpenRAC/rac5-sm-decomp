/* RAC5 role
 * Symbol: func_016780
 * Name: ResetOverlayMatrices
 * Kind: inferred
 * Subsystem: HUD / Overlay setup
 * Confidence: medium
 * Behavior: Clears a byte and two words of state, runs two setup calls, and
 *   fills the matrix D_001FCD30 and its eight copies in D_001FCD70 with a
 *   uniform scale of 0.01. It then selects each of two view records in turn,
 *   applies the mask value 2 to it, and leaves the first record selected.
 * Evidence: func_07DD18 sets the current record pointer from an index and
 *   func_07DCA8 stores a masked value in that record. Accepted neighbours pass
 *   the matrices to the draw calls of an overlay; what the overlay shows is
 *   not established.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x016780; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x016780 */
typedef struct {
    float m[4][4];
} Matrix4;

extern unsigned char D_001FCFB0;
extern int D_001FCD00;
extern int D_001FCD04;
extern Matrix4 D_001FCD30;
extern Matrix4 D_001FCD70[8];

extern void func_018280(void);
extern void func_016110(void);
extern void func_07DD18(int index);
extern void func_07DCA8(unsigned int value);

void func_016780(void)
{
    unsigned int i;
    unsigned int j;

    D_001FCFB0 = 0;
    D_001FCD00 = 0;
    D_001FCD04 = 0;
    func_018280();
    func_016110();
    D_001FCD30.m[0][0] = 0.01f;
    D_001FCD30.m[1][1] = 0.01f;
    D_001FCD30.m[2][2] = 0.01f;
    D_001FCD30.m[3][3] = 1.0f;
    for (i = 0; i < 8; i++) {
        D_001FCD70[i] = D_001FCD30;
    }
    for (j = 0; j < 2; j++) {
        func_07DD18(j);
        func_07DCA8(2);
    }
    func_07DD18(0);
}
