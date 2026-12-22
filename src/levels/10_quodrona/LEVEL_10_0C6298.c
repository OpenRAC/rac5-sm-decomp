/* RAC5 role
 * Symbol: func_0C6298
 * Name: DrawQueuedEntriesReversed
 * Kind: descriptive
 * Subsystem: HUD / Text draw
 * Confidence: medium
 * Behavior: Collects the queued entries into the list at D_003329E0 when the
 *   matching count is under 0x2000, after a preparation call. It then sets up
 *   the draw context at D_003328E0 with a clear value, a rectangle, two
 *   setting pairs and two colours, and draws the entries from last to first,
 *   each with its index and a flag of 14 when its kind is 3. Finally it sets
 *   two bits in the context and finishes it.
 * Evidence: func_01B260 counts matching elements, func_01B338 gathers and
 *   sorts them, and func_0BB588 is called once per entry with two entry fields
 *   and the reversed index. func_0AF820 fills the rectangle passed to
 *   func_0BB1D8. The meaning of the numeric settings is not established.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x0C6298; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x0C6298 */
extern int D_003328E0[];
extern int *D_003329E0[];
extern int D_00209B04;

extern unsigned int func_01B260(int a, int b, int c);
extern void func_01B228(void);
extern int func_01B338(int **arr, int a, int b, int c);
extern int func_0BAE60(int *ctx, int a, int b, int c);
extern int func_0AF820(float f, int a, int *out);
extern int func_0BB1D8(int *ctx, short a, short b, short c, short d);
extern int func_0BB1C0(int *ctx, int a, int b);
extern int func_0BACE0(int *ctx, int a, int b);
extern int func_0BADC0(int *ctx, int a, int b);
extern int func_0BB588(int *ctx, int a, int b, int idx, int c, int d, int e, int f, unsigned int g);
extern int func_0BAF58(int *ctx);

void func_0C6298(void)
{
    int i;
    int n;
    int *e;
    int v[4];

    n = 0;
    if (func_01B260(-1, 0, 0) < 0x2000) {
        func_01B228();
        n = func_01B338(D_003329E0, -1, 0, 0);
    }
    func_0BAE60(D_003328E0, D_00209B04, 0x20800, 0);
    func_0AF820(0.0f, 0x215, v);
    func_0BB1D8(D_003328E0, v[0], v[1], v[2], v[3]);
    func_0BB1C0(D_003328E0, 0x21C, 0x21A);
    func_0BACE0(D_003328E0, 0x40602020, 0xFFB07050);
    for (i = n; i > 0; i--) {
        func_0BADC0(D_003328E0, 1, 1);
        e = D_003329E0[i - 1];
        func_0BB588(D_003328E0, e[1], e[2], i - 1, 0, 0, 0, e[3] == 3 ? 0xE : 0, 0xFFFFFFFF);
    }
    D_003328E0[5] |= 0x14;
    func_0BAF58(D_003328E0);
}
