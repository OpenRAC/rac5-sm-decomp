/* RAC5 role
 * Symbol: func_017608
 * Name: ResetOverlayMatrices
 * Kind: inferred
 * Subsystem: HUD / Overlay setup
 * Confidence: medium
 * Behavior: Clears a byte and two words of state, runs two setup calls, and
 *   fills the matrix D_0024A0B0 and its eight copies in D_0024A0F0 with a
 *   uniform scale of 0.01. It then selects each of two view records in turn,
 *   applies the mask value 2 to it, and leaves the first record selected.
 * Evidence: func_08B0F0 sets the current record pointer from an index and
 *   func_08B080 stores a masked value in that record. Accepted neighbours pass
 *   the matrices to the draw calls of an overlay; what the overlay shows is
 *   not established.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x017608; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x017608 */
typedef struct {
    float m[4][4];
} Matrix4;

extern unsigned char D_0024A330;
extern int D_0024A080;
extern int D_0024A084;
extern Matrix4 D_0024A0B0;
extern Matrix4 D_0024A0F0[8];

extern void func_0192F0(void);
extern void func_016F98(void);
extern void func_08B0F0(int index);
extern void func_08B080(unsigned int value);

void func_017608(void)
{
    unsigned int i;
    unsigned int j;

    D_0024A330 = 0;
    D_0024A080 = 0;
    D_0024A084 = 0;
    func_0192F0();
    func_016F98();
    D_0024A0B0.m[0][0] = 0.01f;
    D_0024A0B0.m[1][1] = 0.01f;
    D_0024A0B0.m[2][2] = 0.01f;
    D_0024A0B0.m[3][3] = 1.0f;
    for (i = 0; i < 8; i++) {
        D_0024A0F0[i] = D_0024A0B0;
    }
    for (j = 0; j < 2; j++) {
        func_08B0F0(j);
        func_08B080(2);
    }
    func_08B0F0(0);
}
