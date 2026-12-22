/* RAC5 role
 * Symbol: func_0158D8
 * Name: ResetOverlayMatrices
 * Kind: inferred
 * Subsystem: HUD / Overlay setup
 * Confidence: medium
 * Behavior: Clears a byte and two words of state, runs two setup calls, and
 *   fills the matrix D_001CF8B0 and its eight copies in D_001CF8F0 with a
 *   uniform scale of 0.01. It then selects each of two view records in turn,
 *   applies the mask value 2 to it, and leaves the first record selected.
 * Evidence: func_079E10 sets the current record pointer from an index and
 *   func_079DA0 stores a masked value in that record. Accepted neighbours pass
 *   the matrices to the draw calls of an overlay; what the overlay shows is
 *   not established.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x0158D8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x0158D8 */
typedef struct {
    float m[4][4];
} Matrix4;

extern unsigned char D_001CFB30;
extern int D_001CF880;
extern int D_001CF884;
extern Matrix4 D_001CF8B0;
extern Matrix4 D_001CF8F0[8];

extern void func_017158(void);
extern void func_015210(void);
extern void func_079E10(int index);
extern void func_079DA0(unsigned int value);

void func_0158D8(void)
{
    unsigned int i;
    unsigned int j;

    D_001CFB30 = 0;
    D_001CF880 = 0;
    D_001CF884 = 0;
    func_017158();
    func_015210();
    D_001CF8B0.m[0][0] = 0.01f;
    D_001CF8B0.m[1][1] = 0.01f;
    D_001CF8B0.m[2][2] = 0.01f;
    D_001CF8B0.m[3][3] = 1.0f;
    for (i = 0; i < 8; i++) {
        D_001CF8F0[i] = D_001CF8B0;
    }
    for (j = 0; j < 2; j++) {
        func_079E10(j);
        func_079DA0(2);
    }
    func_079E10(0);
}
