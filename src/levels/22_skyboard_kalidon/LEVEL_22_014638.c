/* RAC5 role
 * Symbol: func_014638
 * Name: ResetOverlayMatrices
 * Kind: inferred
 * Subsystem: HUD / Overlay setup
 * Confidence: medium
 * Behavior: Clears a byte and two words of state, runs two setup calls, and
 *   fills the matrix D_001814B0 and its eight copies in D_001814F0 with a
 *   uniform scale of 0.01. It then selects each of two view records in turn,
 *   applies the mask value 2 to it, and leaves the first record selected.
 * Evidence: func_079270 sets the current record pointer from an index and
 *   func_079200 stores a masked value in that record. Accepted neighbours pass
 *   the matrices to the draw calls of an overlay; what the overlay shows is
 *   not established.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x014638; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x014638 */
typedef struct {
    float m[4][4];
} Matrix4;

extern unsigned char D_00181730;
extern int D_00181480;
extern int D_00181484;
extern Matrix4 D_001814B0;
extern Matrix4 D_001814F0[8];

extern void func_015D88(void);
extern void func_013FC8(void);
extern void func_079270(int index);
extern void func_079200(unsigned int value);

void func_014638(void)
{
    unsigned int i;
    unsigned int j;

    D_00181730 = 0;
    D_00181480 = 0;
    D_00181484 = 0;
    func_015D88();
    func_013FC8();
    D_001814B0.m[0][0] = 0.01f;
    D_001814B0.m[1][1] = 0.01f;
    D_001814B0.m[2][2] = 0.01f;
    D_001814B0.m[3][3] = 1.0f;
    for (i = 0; i < 8; i++) {
        D_001814F0[i] = D_001814B0;
    }
    for (j = 0; j < 2; j++) {
        func_079270(j);
        func_079200(2);
    }
    func_079270(0);
}
