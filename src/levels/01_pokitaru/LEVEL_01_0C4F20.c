/* RAC5 role
 * Symbol: func_0C4F20
 * Name: DrawQueuedEntriesReversed
 * Kind: descriptive
 * Subsystem: HUD / Text draw
 * Confidence: medium
 * Behavior: Collects the queued entries into the list at D_003295E0 when the
 *   matching count is under 0x2000, after a preparation call. It then sets up
 *   the draw context at D_003294E0 with a clear value, a rectangle, two
 *   setting pairs and two colours, and draws the entries from last to first,
 *   each with its index and a flag of 14 when its kind is 3. Finally it sets
 *   two bits in the context and finishes it.
 * Evidence: func_01BBE0 counts matching elements, func_01BCB8 gathers and
 *   sorts them, and func_0BA240 is called once per entry with two entry fields
 *   and the reversed index. func_0AE708 fills the rectangle passed to
 *   func_0B9E90. The meaning of the numeric settings is not established.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0C4F20; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x0C4F20 */
extern int D_003294E0[];
extern int *D_003295E0[];
extern int D_00200B04;

extern unsigned int func_01BBE0(int a, int b, int c);
extern void func_01BBA8(void);
extern int func_01BCB8(int **arr, int a, int b, int c);
extern int func_0B9B18(int *ctx, int a, int b, int c);
extern int func_0AE708(float f, int a, int *out);
extern int func_0B9E90(int *ctx, short a, short b, short c, short d);
extern int func_0B9E78(int *ctx, int a, int b);
extern int func_0B9998(int *ctx, int a, int b);
extern int func_0B9A78(int *ctx, int a, int b);
extern int func_0BA240(int *ctx, int a, int b, int idx, int c, int d, int e, int f, unsigned int g);
extern int func_0B9C10(int *ctx);

void func_0C4F20(void)
{
    int i;
    int n;
    int *e;
    int v[4];

    n = 0;
    if (func_01BBE0(-1, 0, 0) < 0x2000) {
        func_01BBA8();
        n = func_01BCB8(D_003295E0, -1, 0, 0);
    }
    func_0B9B18(D_003294E0, D_00200B04, 0x20800, 0);
    func_0AE708(0.0f, 0x215, v);
    func_0B9E90(D_003294E0, v[0], v[1], v[2], v[3]);
    func_0B9E78(D_003294E0, 0x21C, 0x21A);
    func_0B9998(D_003294E0, 0x40602020, 0xFFB07050);
    for (i = n; i > 0; i--) {
        func_0B9A78(D_003294E0, 1, 1);
        e = D_003295E0[i - 1];
        func_0BA240(D_003294E0, e[1], e[2], i - 1, 0, 0, 0, e[3] == 3 ? 0xE : 0, 0xFFFFFFFF);
    }
    D_003294E0[5] |= 0x14;
    func_0B9C10(D_003294E0);
}
