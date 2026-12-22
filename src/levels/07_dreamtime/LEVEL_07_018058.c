/* RAC5 role
 * Symbol: func_018058
 * Name: ResetOverlayMatrices
 * Kind: inferred
 * Subsystem: HUD / Overlay setup
 * Confidence: medium
 * Behavior: Clears a byte and two words of state, runs two setup calls, and
 *   fills the matrix D_002451B0 and its eight copies in D_002451F0 with a
 *   uniform scale of 0.01. It then selects each of two view records in turn,
 *   applies the mask value 2 to it, and leaves the first record selected.
 * Evidence: func_089F28 sets the current record pointer from an index and
 *   func_089EB8 stores a masked value in that record. Accepted neighbours pass
 *   the matrices to the draw calls of an overlay; what the overlay shows is
 *   not established.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x018058; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x018058 */
typedef struct {
    float m[4][4];
} Matrix4;

extern unsigned char D_00245430;
extern int D_00245180;
extern int D_00245184;
extern Matrix4 D_002451B0;
extern Matrix4 D_002451F0[8];

extern void func_019D88(void);
extern void func_0179E8(void);
extern void func_089F28(int index);
extern void func_089EB8(unsigned int value);

void func_018058(void)
{
    unsigned int i;
    unsigned int j;

    D_00245430 = 0;
    D_00245180 = 0;
    D_00245184 = 0;
    func_019D88();
    func_0179E8();
    D_002451B0.m[0][0] = 0.01f;
    D_002451B0.m[1][1] = 0.01f;
    D_002451B0.m[2][2] = 0.01f;
    D_002451B0.m[3][3] = 1.0f;
    for (i = 0; i < 8; i++) {
        D_002451F0[i] = D_002451B0;
    }
    for (j = 0; j < 2; j++) {
        func_089F28(j);
        func_089EB8(2);
    }
    func_089F28(0);
}
