/* RAC5 role
 * Symbol: func_016FE0
 * Name: ResetOverlayMatrices
 * Kind: inferred
 * Subsystem: HUD / Overlay setup
 * Confidence: medium
 * Behavior: Clears a byte and two words of state, runs two setup calls, and
 *   fills the matrix D_0021B5B0 and its eight copies in D_0021B5F0 with a
 *   uniform scale of 0.01. It then selects each of two view records in turn,
 *   applies the mask value 2 to it, and leaves the first record selected.
 * Evidence: func_0857B0 sets the current record pointer from an index and
 *   func_085740 stores a masked value in that record. Accepted neighbours pass
 *   the matrices to the draw calls of an overlay; what the overlay shows is
 *   not established.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x016FE0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x016FE0 */
typedef struct {
    float m[4][4];
} Matrix4;

extern unsigned char D_0021B830;
extern int D_0021B580;
extern int D_0021B584;
extern Matrix4 D_0021B5B0;
extern Matrix4 D_0021B5F0[8];

extern void func_018C58(void);
extern void func_016970(void);
extern void func_0857B0(int index);
extern void func_085740(unsigned int value);

void func_016FE0(void)
{
    unsigned int i;
    unsigned int j;

    D_0021B830 = 0;
    D_0021B580 = 0;
    D_0021B584 = 0;
    func_018C58();
    func_016970();
    D_0021B5B0.m[0][0] = 0.01f;
    D_0021B5B0.m[1][1] = 0.01f;
    D_0021B5B0.m[2][2] = 0.01f;
    D_0021B5B0.m[3][3] = 1.0f;
    for (i = 0; i < 8; i++) {
        D_0021B5F0[i] = D_0021B5B0;
    }
    for (j = 0; j < 2; j++) {
        func_0857B0(j);
        func_085740(2);
    }
    func_0857B0(0);
}
