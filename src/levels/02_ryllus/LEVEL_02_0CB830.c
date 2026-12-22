/* RAC5 role
 * Symbol: func_0CB830
 * Name: DrawQueuedEntriesReversed
 * Kind: descriptive
 * Subsystem: HUD / Text draw
 * Confidence: medium
 * Behavior: Collects the queued entries into the list at D_00340AE0 when the
 *   matching count is under 0x2000, after a preparation call. It then sets up
 *   the draw context at D_003409E0 with a clear value, a rectangle, two
 *   setting pairs and two colours, and draws the entries from last to first,
 *   each with its index and a flag of 14 when its kind is 3. Finally it sets
 *   two bits in the context and finishes it.
 * Evidence: func_01C540 counts matching elements, func_01C618 gathers and
 *   sorts them, and func_0C0B50 is called once per entry with two entry fields
 *   and the reversed index. func_0B5018 fills the rectangle passed to
 *   func_0C07A0. The meaning of the numeric settings is not established.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x0CB830; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x0CB830 */
extern int D_003409E0[];
extern int *D_00340AE0[];
extern int D_00215AC4;

extern unsigned int func_01C540(int a, int b, int c);
extern void func_01C508(void);
extern int func_01C618(int **arr, int a, int b, int c);
extern int func_0C0428(int *ctx, int a, int b, int c);
extern int func_0B5018(float f, int a, int *out);
extern int func_0C07A0(int *ctx, short a, short b, short c, short d);
extern int func_0C0788(int *ctx, int a, int b);
extern int func_0C02A8(int *ctx, int a, int b);
extern int func_0C0388(int *ctx, int a, int b);
extern int func_0C0B50(int *ctx, int a, int b, int idx, int c, int d, int e, int f, unsigned int g);
extern int func_0C0520(int *ctx);

void func_0CB830(void)
{
    int i;
    int n;
    int *e;
    int v[4];

    n = 0;
    if (func_01C540(-1, 0, 0) < 0x2000) {
        func_01C508();
        n = func_01C618(D_00340AE0, -1, 0, 0);
    }
    func_0C0428(D_003409E0, D_00215AC4, 0x20800, 0);
    func_0B5018(0.0f, 0x215, v);
    func_0C07A0(D_003409E0, v[0], v[1], v[2], v[3]);
    func_0C0788(D_003409E0, 0x21C, 0x21A);
    func_0C02A8(D_003409E0, 0x40602020, 0xFFB07050);
    for (i = n; i > 0; i--) {
        func_0C0388(D_003409E0, 1, 1);
        e = D_00340AE0[i - 1];
        func_0C0B50(D_003409E0, e[1], e[2], i - 1, 0, 0, 0, e[3] == 3 ? 0xE : 0, 0xFFFFFFFF);
    }
    D_003409E0[5] |= 0x14;
    func_0C0520(D_003409E0);
}
