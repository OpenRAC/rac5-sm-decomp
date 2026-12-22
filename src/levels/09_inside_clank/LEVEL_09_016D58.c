/* RAC5 role
 * Symbol: func_016D58
 * Name: ResetOverlayMatrices
 * Kind: inferred
 * Subsystem: HUD / Overlay setup
 * Confidence: medium
 * Behavior: Clears a byte and two words of state, runs two setup calls, and
 *   fills the matrix D_00217030 and its eight copies in D_00217070 with a
 *   uniform scale of 0.01. It then selects each of two view records in turn,
 *   applies the mask value 2 to it, and leaves the first record selected.
 * Evidence: func_084810 sets the current record pointer from an index and
 *   func_0847A0 stores a masked value in that record. Accepted neighbours pass
 *   the matrices to the draw calls of an overlay; what the overlay shows is
 *   not established.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x016D58; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x016D58 */
typedef struct {
    float m[4][4];
} Matrix4;

extern unsigned char D_002172B0;
extern int D_00217000;
extern int D_00217004;
extern Matrix4 D_00217030;
extern Matrix4 D_00217070[8];

extern void func_018A88(void);
extern void func_0166E8(void);
extern void func_084810(int index);
extern void func_0847A0(unsigned int value);

void func_016D58(void)
{
    unsigned int i;
    unsigned int j;

    D_002172B0 = 0;
    D_00217000 = 0;
    D_00217004 = 0;
    func_018A88();
    func_0166E8();
    D_00217030.m[0][0] = 0.01f;
    D_00217030.m[1][1] = 0.01f;
    D_00217030.m[2][2] = 0.01f;
    D_00217030.m[3][3] = 1.0f;
    for (i = 0; i < 8; i++) {
        D_00217070[i] = D_00217030;
    }
    for (j = 0; j < 2; j++) {
        func_084810(j);
        func_0847A0(2);
    }
    func_084810(0);
}
