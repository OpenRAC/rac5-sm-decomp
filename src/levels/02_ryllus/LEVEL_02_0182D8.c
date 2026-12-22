/* RAC5 role
 * Symbol: func_0182D8
 * Name: ResetOverlayMatrices
 * Kind: inferred
 * Subsystem: HUD / Overlay setup
 * Confidence: medium
 * Behavior: Clears a byte and two words of state, runs two setup calls, and
 *   fills the matrix D_00246DB0 and its eight copies in D_00246DF0 with a
 *   uniform scale of 0.01. It then selects each of two view records in turn,
 *   applies the mask value 2 to it, and leaves the first record selected.
 * Evidence: func_08E788 sets the current record pointer from an index and
 *   func_08E718 stores a masked value in that record. Accepted neighbours pass
 *   the matrices to the draw calls of an overlay; what the overlay shows is
 *   not established.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x0182D8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x0182D8 */
typedef struct {
    float m[4][4];
} Matrix4;

extern unsigned char D_00247030;
extern int D_00246D80;
extern int D_00246D84;
extern Matrix4 D_00246DB0;
extern Matrix4 D_00246DF0[8];

extern void func_01A018(void);
extern void func_017C68(void);
extern void func_08E788(int index);
extern void func_08E718(unsigned int value);

void func_0182D8(void)
{
    unsigned int i;
    unsigned int j;

    D_00247030 = 0;
    D_00246D80 = 0;
    D_00246D84 = 0;
    func_01A018();
    func_017C68();
    D_00246DB0.m[0][0] = 0.01f;
    D_00246DB0.m[1][1] = 0.01f;
    D_00246DB0.m[2][2] = 0.01f;
    D_00246DB0.m[3][3] = 1.0f;
    for (i = 0; i < 8; i++) {
        D_00246DF0[i] = D_00246DB0;
    }
    for (j = 0; j < 2; j++) {
        func_08E788(j);
        func_08E718(2);
    }
    func_08E788(0);
}
