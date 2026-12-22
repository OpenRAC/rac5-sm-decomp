/* RAC5 role
 * Symbol: func_0155C8
 * Name: ResetOverlayMatrices
 * Kind: inferred
 * Subsystem: HUD / Overlay setup
 * Confidence: medium
 * Behavior: Clears a byte and two words of state, runs two setup calls, and
 *   fills the matrix D_001DE930 and its eight copies in D_001DE970 with a
 *   uniform scale of 0.01. It then selects each of two view records in turn,
 *   applies the mask value 2 to it, and leaves the first record selected.
 * Evidence: func_078D18 sets the current record pointer from an index and
 *   func_078CA8 stores a masked value in that record. Accepted neighbours pass
 *   the matrices to the draw calls of an overlay; what the overlay shows is
 *   not established.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x0155C8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x0155C8 */
typedef struct {
    float m[4][4];
} Matrix4;

extern unsigned char D_001DEBB0;
extern int D_001DE900;
extern int D_001DE904;
extern Matrix4 D_001DE930;
extern Matrix4 D_001DE970[8];

extern void func_016DF8(void);
extern void func_014F00(void);
extern void func_078D18(int index);
extern void func_078CA8(unsigned int value);

void func_0155C8(void)
{
    unsigned int i;
    unsigned int j;

    D_001DEBB0 = 0;
    D_001DE900 = 0;
    D_001DE904 = 0;
    func_016DF8();
    func_014F00();
    D_001DE930.m[0][0] = 0.01f;
    D_001DE930.m[1][1] = 0.01f;
    D_001DE930.m[2][2] = 0.01f;
    D_001DE930.m[3][3] = 1.0f;
    for (i = 0; i < 8; i++) {
        D_001DE970[i] = D_001DE930;
    }
    for (j = 0; j < 2; j++) {
        func_078D18(j);
        func_078CA8(2);
    }
    func_078D18(0);
}
