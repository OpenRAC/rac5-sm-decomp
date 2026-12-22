/* RAC5 role
 * Symbol: func_016FB0
 * Name: ResetOverlayMatrices
 * Kind: inferred
 * Subsystem: HUD / Overlay setup
 * Confidence: medium
 * Behavior: Clears a byte and two words of state, runs two setup calls, and
 *   fills the matrix D_00238CB0 and its eight copies in D_00238CF0 with a
 *   uniform scale of 0.01. It then selects each of two view records in turn,
 *   applies the mask value 2 to it, and leaves the first record selected.
 * Evidence: func_0881C0 sets the current record pointer from an index and
 *   func_088150 stores a masked value in that record. Accepted neighbours pass
 *   the matrices to the draw calls of an overlay; what the overlay shows is
 *   not established.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x016FB0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x016FB0 */
typedef struct {
    float m[4][4];
} Matrix4;

extern unsigned char D_00238F30;
extern int D_00238C80;
extern int D_00238C84;
extern Matrix4 D_00238CB0;
extern Matrix4 D_00238CF0[8];

extern void func_018CB0(void);
extern void func_016940(void);
extern void func_0881C0(int index);
extern void func_088150(unsigned int value);

void func_016FB0(void)
{
    unsigned int i;
    unsigned int j;

    D_00238F30 = 0;
    D_00238C80 = 0;
    D_00238C84 = 0;
    func_018CB0();
    func_016940();
    D_00238CB0.m[0][0] = 0.01f;
    D_00238CB0.m[1][1] = 0.01f;
    D_00238CB0.m[2][2] = 0.01f;
    D_00238CB0.m[3][3] = 1.0f;
    for (i = 0; i < 8; i++) {
        D_00238CF0[i] = D_00238CB0;
    }
    for (j = 0; j < 2; j++) {
        func_0881C0(j);
        func_088150(2);
    }
    func_0881C0(0);
}
