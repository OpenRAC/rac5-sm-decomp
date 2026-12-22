/* RAC5 role
 * Symbol: func_014208
 * Name: ResetOverlayMatrices
 * Kind: inferred
 * Subsystem: HUD / Overlay setup
 * Confidence: medium
 * Behavior: Clears a byte and two words of state, runs two setup calls, and
 *   fills the matrix D_00177A30 and its eight copies in D_00177A70 with a
 *   uniform scale of 0.01. It then selects each of two view records in turn,
 *   applies the mask value 2 to it, and leaves the first record selected.
 * Evidence: func_06C538 sets the current record pointer from an index and
 *   func_06C4C8 stores a masked value in that record. Accepted neighbours pass
 *   the matrices to the draw calls of an overlay; what the overlay shows is
 *   not established.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x014208; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_15.REL:0x014208 */
typedef struct {
    float m[4][4];
} Matrix4;

extern unsigned char D_00177CB0;
extern int D_00177A00;
extern int D_00177A04;
extern Matrix4 D_00177A30;
extern Matrix4 D_00177A70[8];

extern void func_015960(void);
extern void func_013B98(void);
extern void func_06C538(int index);
extern void func_06C4C8(unsigned int value);

void func_014208(void)
{
    unsigned int i;
    unsigned int j;

    D_00177CB0 = 0;
    D_00177A00 = 0;
    D_00177A04 = 0;
    func_015960();
    func_013B98();
    D_00177A30.m[0][0] = 0.01f;
    D_00177A30.m[1][1] = 0.01f;
    D_00177A30.m[2][2] = 0.01f;
    D_00177A30.m[3][3] = 1.0f;
    for (i = 0; i < 8; i++) {
        D_00177A70[i] = D_00177A30;
    }
    for (j = 0; j < 2; j++) {
        func_06C538(j);
        func_06C4C8(2);
    }
    func_06C538(0);
}
