/* RAC5 role
 * Symbol: func_0B3970
 * Name: DrawQueuedEntriesReversed
 * Kind: descriptive
 * Subsystem: HUD / Text draw
 * Confidence: medium
 * Behavior: Collects the queued entries into the list at D_00268820 when the
 *   matching count is under 0x2000, after a preparation call. It then sets up
 *   the draw context at D_00268720 with a clear value, a rectangle, two
 *   setting pairs and two colours, and draws the entries from last to first,
 *   each with its index and a flag of 14 when its kind is 3. Finally it sets
 *   two bits in the context and finishes it.
 * Evidence: func_019BD0 counts matching elements, func_019CA8 gathers and
 *   sorts them, and func_0A87D0 is called once per entry with two entry fields
 *   and the reversed index. func_09C2F0 fills the rectangle passed to
 *   func_0A8420. The meaning of the numeric settings is not established.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x0B3970; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x0B3970 */
extern int D_00268720[];
extern int *D_00268820[];
extern int D_001A217C;

extern unsigned int func_019BD0(int a, int b, int c);
extern void func_019B98(void);
extern int func_019CA8(int **arr, int a, int b, int c);
extern int func_0A80A8(int *ctx, int a, int b, int c);
extern int func_09C2F0(float f, int a, int *out);
extern int func_0A8420(int *ctx, short a, short b, short c, short d);
extern int func_0A8408(int *ctx, int a, int b);
extern int func_0A7F28(int *ctx, int a, int b);
extern int func_0A8008(int *ctx, int a, int b);
extern int func_0A87D0(int *ctx, int a, int b, int idx, int c, int d, int e, int f, unsigned int g);
extern int func_0A81A0(int *ctx);

void func_0B3970(void)
{
    int i;
    int n;
    int *e;
    int v[4];

    n = 0;
    if (func_019BD0(-1, 0, 0) < 0x2000) {
        func_019B98();
        n = func_019CA8(D_00268820, -1, 0, 0);
    }
    func_0A80A8(D_00268720, D_001A217C, 0x20800, 0);
    func_09C2F0(0.0f, 0x215, v);
    func_0A8420(D_00268720, v[0], v[1], v[2], v[3]);
    func_0A8408(D_00268720, 0x21C, 0x21A);
    func_0A7F28(D_00268720, 0x40602020, 0xFFB07050);
    for (i = n; i > 0; i--) {
        func_0A8008(D_00268720, 1, 1);
        e = D_00268820[i - 1];
        func_0A87D0(D_00268720, e[1], e[2], i - 1, 0, 0, 0, e[3] == 3 ? 0xE : 0, 0xFFFFFFFF);
    }
    D_00268720[5] |= 0x14;
    func_0A81A0(D_00268720);
}
