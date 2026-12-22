/* RAC5 role
 * Symbol: func_015EB8
 * Name: ResetOverlayMatrices
 * Kind: inferred
 * Subsystem: HUD / Overlay setup
 * Confidence: medium
 * Behavior: Clears a byte and two words of state, runs two setup calls, and
 *   fills the matrix D_001DE5B0 and its eight copies in D_001DE5F0 with a
 *   uniform scale of 0.01. It then selects each of two view records in turn,
 *   applies the mask value 2 to it, and leaves the first record selected.
 * Evidence: func_079398 sets the current record pointer from an index and
 *   func_079328 stores a masked value in that record. Accepted neighbours pass
 *   the matrices to the draw calls of an overlay; what the overlay shows is
 *   not established.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x015EB8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x015EB8 */
typedef struct {
    float m[4][4];
} Matrix4;

extern unsigned char D_001DE830;
extern int D_001DE580;
extern int D_001DE584;
extern Matrix4 D_001DE5B0;
extern Matrix4 D_001DE5F0[8];

extern void func_0177A8(void);
extern void func_0157F0(void);
extern void func_079398(int index);
extern void func_079328(unsigned int value);

void func_015EB8(void)
{
    unsigned int i;
    unsigned int j;

    D_001DE830 = 0;
    D_001DE580 = 0;
    D_001DE584 = 0;
    func_0177A8();
    func_0157F0();
    D_001DE5B0.m[0][0] = 0.01f;
    D_001DE5B0.m[1][1] = 0.01f;
    D_001DE5B0.m[2][2] = 0.01f;
    D_001DE5B0.m[3][3] = 1.0f;
    for (i = 0; i < 8; i++) {
        D_001DE5F0[i] = D_001DE5B0;
    }
    for (j = 0; j < 2; j++) {
        func_079398(j);
        func_079328(2);
    }
    func_079398(0);
}
