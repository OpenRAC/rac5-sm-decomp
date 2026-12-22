/* RAC5 role
 * Symbol: func_0B3408
 * Name: DrawQueuedEntriesReversed
 * Kind: descriptive
 * Subsystem: HUD / Text draw
 * Confidence: medium
 * Behavior: Collects the queued entries into the list at D_002778A0 when the
 *   matching count is under 0x2000, after a preparation call. It then sets up
 *   the draw context at D_002777A0 with a clear value, a rectangle, two
 *   setting pairs and two colours, and draws the entries from last to first,
 *   each with its index and a flag of 14 when its kind is 3. Finally it sets
 *   two bits in the context and finishes it.
 * Evidence: func_019898 counts matching elements, func_019970 gathers and
 *   sorts them, and func_0A8268 is called once per entry with two entry fields
 *   and the reversed index. func_09BE08 fills the rectangle passed to
 *   func_0A7EB8. The meaning of the numeric settings is not established.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x0B3408; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x0B3408 */
extern int D_002777A0[];
extern int *D_002778A0[];
extern int D_001AFFFC;

extern unsigned int func_019898(int a, int b, int c);
extern void func_019860(void);
extern int func_019970(int **arr, int a, int b, int c);
extern int func_0A7B40(int *ctx, int a, int b, int c);
extern int func_09BE08(float f, int a, int *out);
extern int func_0A7EB8(int *ctx, short a, short b, short c, short d);
extern int func_0A7EA0(int *ctx, int a, int b);
extern int func_0A79C0(int *ctx, int a, int b);
extern int func_0A7AA0(int *ctx, int a, int b);
extern int func_0A8268(int *ctx, int a, int b, int idx, int c, int d, int e, int f, unsigned int g);
extern int func_0A7C38(int *ctx);

void func_0B3408(void)
{
    int i;
    int n;
    int *e;
    int v[4];

    n = 0;
    if (func_019898(-1, 0, 0) < 0x2000) {
        func_019860();
        n = func_019970(D_002778A0, -1, 0, 0);
    }
    func_0A7B40(D_002777A0, D_001AFFFC, 0x20800, 0);
    func_09BE08(0.0f, 0x215, v);
    func_0A7EB8(D_002777A0, v[0], v[1], v[2], v[3]);
    func_0A7EA0(D_002777A0, 0x21C, 0x21A);
    func_0A79C0(D_002777A0, 0x40602020, 0xFFB07050);
    for (i = n; i > 0; i--) {
        func_0A7AA0(D_002777A0, 1, 1);
        e = D_002778A0[i - 1];
        func_0A8268(D_002777A0, e[1], e[2], i - 1, 0, 0, 0, e[3] == 3 ? 0xE : 0, 0xFFFFFFFF);
    }
    D_002777A0[5] |= 0x14;
    func_0A7C38(D_002777A0);
}
