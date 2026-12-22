/* RAC5 role
 * Symbol: func_0C4D08
 * Name: DrawQueuedEntriesReversed
 * Kind: descriptive
 * Subsystem: HUD / Text draw
 * Confidence: medium
 * Behavior: Collects the queued entries into the list at D_00344460 when the
 *   matching count is under 0x2000, after a preparation call. It then sets up
 *   the draw context at D_00344360 with a clear value, a rectangle, two
 *   setting pairs and two colours, and draws the entries from last to first,
 *   each with its index and a flag of 14 when its kind is 3. Finally it sets
 *   two bits in the context and finishes it.
 * Evidence: func_01B948 counts matching elements, func_01BA20 gathers and
 *   sorts them, and func_0BA028 is called once per entry with two entry fields
 *   and the reversed index. func_0AE488 fills the rectangle passed to
 *   func_0B9C78. The meaning of the numeric settings is not established.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x0C4D08; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x0C4D08 */
extern int D_00344360[];
extern int *D_00344460[];
extern int D_00219184;

extern unsigned int func_01B948(int a, int b, int c);
extern void func_01B910(void);
extern int func_01BA20(int **arr, int a, int b, int c);
extern int func_0B9900(int *ctx, int a, int b, int c);
extern int func_0AE488(float f, int a, int *out);
extern int func_0B9C78(int *ctx, short a, short b, short c, short d);
extern int func_0B9C60(int *ctx, int a, int b);
extern int func_0B9780(int *ctx, int a, int b);
extern int func_0B9860(int *ctx, int a, int b);
extern int func_0BA028(int *ctx, int a, int b, int idx, int c, int d, int e, int f, unsigned int g);
extern int func_0B99F8(int *ctx);

void func_0C4D08(void)
{
    int i;
    int n;
    int *e;
    int v[4];

    n = 0;
    if (func_01B948(-1, 0, 0) < 0x2000) {
        func_01B910();
        n = func_01BA20(D_00344460, -1, 0, 0);
    }
    func_0B9900(D_00344360, D_00219184, 0x20800, 0);
    func_0AE488(0.0f, 0x215, v);
    func_0B9C78(D_00344360, v[0], v[1], v[2], v[3]);
    func_0B9C60(D_00344360, 0x21C, 0x21A);
    func_0B9780(D_00344360, 0x40602020, 0xFFB07050);
    for (i = n; i > 0; i--) {
        func_0B9860(D_00344360, 1, 1);
        e = D_00344460[i - 1];
        func_0BA028(D_00344360, e[1], e[2], i - 1, 0, 0, 0, e[3] == 3 ? 0xE : 0, 0xFFFFFFFF);
    }
    D_00344360[5] |= 0x14;
    func_0B99F8(D_00344360);
}
