/* RAC5 role
 * Symbol: func_017948
 * Name: ResetOverlayMatrices
 * Kind: inferred
 * Subsystem: HUD / Overlay setup
 * Confidence: medium
 * Behavior: Clears a byte and two words of state, runs two setup calls, and
 *   fills the matrix D_0022F8B0 and its eight copies in D_0022F8F0 with a
 *   uniform scale of 0.01. It then selects each of two view records in turn,
 *   applies the mask value 2 to it, and leaves the first record selected.
 * Evidence: func_087E58 sets the current record pointer from an index and
 *   func_087DE8 stores a masked value in that record. Accepted neighbours pass
 *   the matrices to the draw calls of an overlay; what the overlay shows is
 *   not established.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x017948; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x017948 */
typedef struct {
    float m[4][4];
} Matrix4;

extern unsigned char D_0022FB30;
extern int D_0022F880;
extern int D_0022F884;
extern Matrix4 D_0022F8B0;
extern Matrix4 D_0022F8F0[8];

extern void func_019618(void);
extern void func_0172D8(void);
extern void func_087E58(int index);
extern void func_087DE8(unsigned int value);

void func_017948(void)
{
    unsigned int i;
    unsigned int j;

    D_0022FB30 = 0;
    D_0022F880 = 0;
    D_0022F884 = 0;
    func_019618();
    func_0172D8();
    D_0022F8B0.m[0][0] = 0.01f;
    D_0022F8B0.m[1][1] = 0.01f;
    D_0022F8B0.m[2][2] = 0.01f;
    D_0022F8B0.m[3][3] = 1.0f;
    for (i = 0; i < 8; i++) {
        D_0022F8F0[i] = D_0022F8B0;
    }
    for (j = 0; j < 2; j++) {
        func_087E58(j);
        func_087DE8(2);
    }
    func_087E58(0);
}
