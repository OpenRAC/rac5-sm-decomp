/* RAC5 role
 * Symbol: func_0176F8
 * Name: ResetOverlayMatrices
 * Kind: inferred
 * Subsystem: HUD / Overlay setup
 * Confidence: medium
 * Behavior: Clears a byte and two words of state, runs two setup calls, and
 *   fills the matrix D_0024A730 and its eight copies in D_0024A770 with a
 *   uniform scale of 0.01. It then selects each of two view records in turn,
 *   applies the mask value 2 to it, and leaves the first record selected.
 * Evidence: func_087CB0 sets the current record pointer from an index and
 *   func_087C40 stores a masked value in that record. Accepted neighbours pass
 *   the matrices to the draw calls of an overlay; what the overlay shows is
 *   not established.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x0176F8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x0176F8 */
typedef struct {
    float m[4][4];
} Matrix4;

extern unsigned char D_0024A9B0;
extern int D_0024A700;
extern int D_0024A704;
extern Matrix4 D_0024A730;
extern Matrix4 D_0024A770[8];

extern void func_019428(void);
extern void func_017088(void);
extern void func_087CB0(int index);
extern void func_087C40(unsigned int value);

void func_0176F8(void)
{
    unsigned int i;
    unsigned int j;

    D_0024A9B0 = 0;
    D_0024A700 = 0;
    D_0024A704 = 0;
    func_019428();
    func_017088();
    D_0024A730.m[0][0] = 0.01f;
    D_0024A730.m[1][1] = 0.01f;
    D_0024A730.m[2][2] = 0.01f;
    D_0024A730.m[3][3] = 1.0f;
    for (i = 0; i < 8; i++) {
        D_0024A770[i] = D_0024A730;
    }
    for (j = 0; j < 2; j++) {
        func_087CB0(j);
        func_087C40(2);
    }
    func_087CB0(0);
}
