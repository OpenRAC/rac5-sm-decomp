/* RAC5 role
 * Symbol: func_015C78
 * Name: ResetOverlayMatrices
 * Kind: inferred
 * Subsystem: HUD / Overlay setup
 * Confidence: medium
 * Behavior: Clears a byte and two words of state, runs two setup calls, and
 *   fills the matrix D_001DE730 and its eight copies in D_001DE770 with a
 *   uniform scale of 0.01. It then selects each of two view records in turn,
 *   applies the mask value 2 to it, and leaves the first record selected.
 * Evidence: func_079880 sets the current record pointer from an index and
 *   func_079810 stores a masked value in that record. Accepted neighbours pass
 *   the matrices to the draw calls of an overlay; what the overlay shows is
 *   not established.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x015C78; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x015C78 */
typedef struct {
    float m[4][4];
} Matrix4;

extern unsigned char D_001DE9B0;
extern int D_001DE700;
extern int D_001DE704;
extern Matrix4 D_001DE730;
extern Matrix4 D_001DE770[8];

extern void func_0174A8(void);
extern void func_0155B0(void);
extern void func_079880(int index);
extern void func_079810(unsigned int value);

void func_015C78(void)
{
    unsigned int i;
    unsigned int j;

    D_001DE9B0 = 0;
    D_001DE700 = 0;
    D_001DE704 = 0;
    func_0174A8();
    func_0155B0();
    D_001DE730.m[0][0] = 0.01f;
    D_001DE730.m[1][1] = 0.01f;
    D_001DE730.m[2][2] = 0.01f;
    D_001DE730.m[3][3] = 1.0f;
    for (i = 0; i < 8; i++) {
        D_001DE770[i] = D_001DE730;
    }
    for (j = 0; j < 2; j++) {
        func_079880(j);
        func_079810(2);
    }
    func_079880(0);
}
