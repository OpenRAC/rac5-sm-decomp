/* RAC5 role
 * Symbol: func_0165B8
 * Name: ResetOverlayMatrices
 * Kind: inferred
 * Subsystem: HUD / Overlay setup
 * Confidence: medium
 * Behavior: Clears a byte and two words of state, runs two setup calls, and
 *   fills the matrix D_001FB7B0 and its eight copies in D_001FB7F0 with a
 *   uniform scale of 0.01. It then selects each of two view records in turn,
 *   applies the mask value 2 to it, and leaves the first record selected.
 * Evidence: func_0810F8 sets the current record pointer from an index and
 *   func_081088 stores a masked value in that record. Accepted neighbours pass
 *   the matrices to the draw calls of an overlay; what the overlay shows is
 *   not established.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x0165B8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x0165B8 */
typedef struct {
    float m[4][4];
} Matrix4;

extern unsigned char D_001FBA30;
extern int D_001FB780;
extern int D_001FB784;
extern Matrix4 D_001FB7B0;
extern Matrix4 D_001FB7F0[8];

extern void func_017D60(void);
extern void func_015F48(void);
extern void func_0810F8(int index);
extern void func_081088(unsigned int value);

void func_0165B8(void)
{
    unsigned int i;
    unsigned int j;

    D_001FBA30 = 0;
    D_001FB780 = 0;
    D_001FB784 = 0;
    func_017D60();
    func_015F48();
    D_001FB7B0.m[0][0] = 0.01f;
    D_001FB7B0.m[1][1] = 0.01f;
    D_001FB7B0.m[2][2] = 0.01f;
    D_001FB7B0.m[3][3] = 1.0f;
    for (i = 0; i < 8; i++) {
        D_001FB7F0[i] = D_001FB7B0;
    }
    for (j = 0; j < 2; j++) {
        func_0810F8(j);
        func_081088(2);
    }
    func_0810F8(0);
}
