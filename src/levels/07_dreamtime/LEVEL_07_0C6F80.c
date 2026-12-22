/* RAC5 role
 * Symbol: func_0C6F80
 * Name: DrawQueuedEntriesReversed
 * Kind: descriptive
 * Subsystem: HUD / Text draw
 * Confidence: medium
 * Behavior: Collects the queued entries into the list at D_0033EEE0 when the
 *   matching count is under 0x2000, after a preparation call. It then sets up
 *   the draw context at D_0033EDE0 with a clear value, a rectangle, two
 *   setting pairs and two colours, and draws the entries from last to first,
 *   each with its index and a flag of 14 when its kind is 3. Finally it sets
 *   two bits in the context and finishes it.
 * Evidence: func_01C2A0 counts matching elements, func_01C378 gathers and
 *   sorts them, and func_0BC2A0 is called once per entry with two entry fields
 *   and the reversed index. func_0B0708 fills the rectangle passed to
 *   func_0BBEF0. The meaning of the numeric settings is not established.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x0C6F80; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x0C6F80 */
extern int D_0033EDE0[];
extern int *D_0033EEE0[];
extern int D_00214E04;

extern unsigned int func_01C2A0(int a, int b, int c);
extern void func_01C268(void);
extern int func_01C378(int **arr, int a, int b, int c);
extern int func_0BBB78(int *ctx, int a, int b, int c);
extern int func_0B0708(float f, int a, int *out);
extern int func_0BBEF0(int *ctx, short a, short b, short c, short d);
extern int func_0BBED8(int *ctx, int a, int b);
extern int func_0BB9F8(int *ctx, int a, int b);
extern int func_0BBAD8(int *ctx, int a, int b);
extern int func_0BC2A0(int *ctx, int a, int b, int idx, int c, int d, int e, int f, unsigned int g);
extern int func_0BBC70(int *ctx);

void func_0C6F80(void)
{
    int i;
    int n;
    int *e;
    int v[4];

    n = 0;
    if (func_01C2A0(-1, 0, 0) < 0x2000) {
        func_01C268();
        n = func_01C378(D_0033EEE0, -1, 0, 0);
    }
    func_0BBB78(D_0033EDE0, D_00214E04, 0x20800, 0);
    func_0B0708(0.0f, 0x215, v);
    func_0BBEF0(D_0033EDE0, v[0], v[1], v[2], v[3]);
    func_0BBED8(D_0033EDE0, 0x21C, 0x21A);
    func_0BB9F8(D_0033EDE0, 0x40602020, 0xFFB07050);
    for (i = n; i > 0; i--) {
        func_0BBAD8(D_0033EDE0, 1, 1);
        e = D_0033EEE0[i - 1];
        func_0BC2A0(D_0033EDE0, e[1], e[2], i - 1, 0, 0, 0, e[3] == 3 ? 0xE : 0, 0xFFFFFFFF);
    }
    D_0033EDE0[5] |= 0x14;
    func_0BBC70(D_0033EDE0);
}
