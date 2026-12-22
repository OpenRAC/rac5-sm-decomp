/* RAC5 role
 * Symbol: func_0B4430
 * Name: DrawQueuedEntriesReversed
 * Kind: descriptive
 * Subsystem: HUD / Text draw
 * Confidence: medium
 * Behavior: Collects the queued entries into the list at D_00277520 when the
 *   matching count is under 0x2000, after a preparation call. It then sets up
 *   the draw context at D_00277420 with a clear value, a rectangle, two
 *   setting pairs and two colours, and draws the entries from last to first,
 *   each with its index and a flag of 14 when its kind is 3. Finally it sets
 *   two bits in the context and finishes it.
 * Evidence: func_01A250 counts matching elements, func_01A328 gathers and
 *   sorts them, and func_0A9290 is called once per entry with two entry fields
 *   and the reversed index. func_09CDF8 fills the rectangle passed to
 *   func_0A8EE0. The meaning of the numeric settings is not established.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x0B4430; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x0B4430 */
extern int D_00277420[];
extern int *D_00277520[];
extern int D_001AEB7C;

extern unsigned int func_01A250(int a, int b, int c);
extern void func_01A218(void);
extern int func_01A328(int **arr, int a, int b, int c);
extern int func_0A8B68(int *ctx, int a, int b, int c);
extern int func_09CDF8(float f, int a, int *out);
extern int func_0A8EE0(int *ctx, short a, short b, short c, short d);
extern int func_0A8EC8(int *ctx, int a, int b);
extern int func_0A89E8(int *ctx, int a, int b);
extern int func_0A8AC8(int *ctx, int a, int b);
extern int func_0A9290(int *ctx, int a, int b, int idx, int c, int d, int e, int f, unsigned int g);
extern int func_0A8C60(int *ctx);

void func_0B4430(void)
{
    int i;
    int n;
    int *e;
    int v[4];

    n = 0;
    if (func_01A250(-1, 0, 0) < 0x2000) {
        func_01A218();
        n = func_01A328(D_00277520, -1, 0, 0);
    }
    func_0A8B68(D_00277420, D_001AEB7C, 0x20800, 0);
    func_09CDF8(0.0f, 0x215, v);
    func_0A8EE0(D_00277420, v[0], v[1], v[2], v[3]);
    func_0A8EC8(D_00277420, 0x21C, 0x21A);
    func_0A89E8(D_00277420, 0x40602020, 0xFFB07050);
    for (i = n; i > 0; i--) {
        func_0A8AC8(D_00277420, 1, 1);
        e = D_00277520[i - 1];
        func_0A9290(D_00277420, e[1], e[2], i - 1, 0, 0, 0, e[3] == 3 ? 0xE : 0, 0xFFFFFFFF);
    }
    D_00277420[5] |= 0x14;
    func_0A8C60(D_00277420);
}
