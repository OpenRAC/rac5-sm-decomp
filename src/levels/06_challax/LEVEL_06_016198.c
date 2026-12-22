/* RAC5 role
 * Symbol: func_016198
 * Name: ResetOverlayMatrices
 * Kind: inferred
 * Subsystem: HUD / Overlay setup
 * Confidence: medium
 * Behavior: Clears a byte and two words of state, runs two setup calls, and
 *   fills the matrix D_0021C630 and its eight copies in D_0021C670 with a
 *   uniform scale of 0.01. It then selects each of two view records in turn,
 *   applies the mask value 2 to it, and leaves the first record selected.
 * Evidence: func_080CD0 sets the current record pointer from an index and
 *   func_080C60 stores a masked value in that record. Accepted neighbours pass
 *   the matrices to the draw calls of an overlay; what the overlay shows is
 *   not established.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x016198; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x016198 */
typedef struct {
    float m[4][4];
} Matrix4;

extern unsigned char D_0021C8B0;
extern int D_0021C600;
extern int D_0021C604;
extern Matrix4 D_0021C630;
extern Matrix4 D_0021C670[8];

extern void func_017EC8(void);
extern void func_015B28(void);
extern void func_080CD0(int index);
extern void func_080C60(unsigned int value);

void func_016198(void)
{
    unsigned int i;
    unsigned int j;

    D_0021C8B0 = 0;
    D_0021C600 = 0;
    D_0021C604 = 0;
    func_017EC8();
    func_015B28();
    D_0021C630.m[0][0] = 0.01f;
    D_0021C630.m[1][1] = 0.01f;
    D_0021C630.m[2][2] = 0.01f;
    D_0021C630.m[3][3] = 1.0f;
    for (i = 0; i < 8; i++) {
        D_0021C670[i] = D_0021C630;
    }
    for (j = 0; j < 2; j++) {
        func_080CD0(j);
        func_080C60(2);
    }
    func_080CD0(0);
}
