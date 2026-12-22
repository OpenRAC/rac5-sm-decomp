/* RAC5 role
 * Symbol: func_018238
 * Name: ResetOverlayMatrices
 * Kind: inferred
 * Subsystem: HUD / Overlay setup
 * Confidence: medium
 * Behavior: Clears a byte and two words of state, runs two setup calls, and
 *   fills the matrix D_0027EB30 and its eight copies in D_0027EB70 with a
 *   uniform scale of 0.01. It then selects each of two view records in turn,
 *   applies the mask value 2 to it, and leaves the first record selected.
 * Evidence: func_08FEA8 sets the current record pointer from an index and
 *   func_08FE38 stores a masked value in that record. Accepted neighbours pass
 *   the matrices to the draw calls of an overlay; what the overlay shows is
 *   not established.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x018238; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x018238 */
typedef struct {
    float m[4][4];
} Matrix4;

extern unsigned char D_0027EDB0;
extern int D_0027EB00;
extern int D_0027EB04;
extern Matrix4 D_0027EB30;
extern Matrix4 D_0027EB70[8];

extern void func_01A008(void);
extern void func_017BC8(void);
extern void func_08FEA8(int index);
extern void func_08FE38(unsigned int value);

void func_018238(void)
{
    unsigned int i;
    unsigned int j;

    D_0027EDB0 = 0;
    D_0027EB00 = 0;
    D_0027EB04 = 0;
    func_01A008();
    func_017BC8();
    D_0027EB30.m[0][0] = 0.01f;
    D_0027EB30.m[1][1] = 0.01f;
    D_0027EB30.m[2][2] = 0.01f;
    D_0027EB30.m[3][3] = 1.0f;
    for (i = 0; i < 8; i++) {
        D_0027EB70[i] = D_0027EB30;
    }
    for (j = 0; j < 2; j++) {
        func_08FEA8(j);
        func_08FE38(2);
    }
    func_08FEA8(0);
}
