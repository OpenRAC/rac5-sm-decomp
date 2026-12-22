/* RAC5 role
 * Symbol: func_0BE7E8
 * Name: DrawQueuedEntriesReversed
 * Kind: descriptive
 * Subsystem: HUD / Text draw
 * Confidence: medium
 * Behavior: Collects the queued entries into the list at D_002F54A0 when the
 *   matching count is under 0x2000, after a preparation call. It then sets up
 *   the draw context at D_002F53A0 with a clear value, a rectangle, two
 *   setting pairs and two colours, and draws the entries from last to first,
 *   each with its index and a flag of 14 when its kind is 3. Finally it sets
 *   two bits in the context and finishes it.
 * Evidence: func_01A1D0 counts matching elements, func_01A2A8 gathers and
 *   sorts them, and func_0B3AD0 is called once per entry with two entry fields
 *   and the reversed index. func_0A7F80 fills the rectangle passed to
 *   func_0B3720. The meaning of the numeric settings is not established.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x0BE7E8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x0BE7E8 */
extern int D_002F53A0[];
extern int *D_002F54A0[];
extern int D_001D1784;

extern unsigned int func_01A1D0(int a, int b, int c);
extern void func_01A198(void);
extern int func_01A2A8(int **arr, int a, int b, int c);
extern int func_0B33A8(int *ctx, int a, int b, int c);
extern int func_0A7F80(float f, int a, int *out);
extern int func_0B3720(int *ctx, short a, short b, short c, short d);
extern int func_0B3708(int *ctx, int a, int b);
extern int func_0B3228(int *ctx, int a, int b);
extern int func_0B3308(int *ctx, int a, int b);
extern int func_0B3AD0(int *ctx, int a, int b, int idx, int c, int d, int e, int f, unsigned int g);
extern int func_0B34A0(int *ctx);

void func_0BE7E8(void)
{
    int i;
    int n;
    int *e;
    int v[4];

    n = 0;
    if (func_01A1D0(-1, 0, 0) < 0x2000) {
        func_01A198();
        n = func_01A2A8(D_002F54A0, -1, 0, 0);
    }
    func_0B33A8(D_002F53A0, D_001D1784, 0x20800, 0);
    func_0A7F80(0.0f, 0x215, v);
    func_0B3720(D_002F53A0, v[0], v[1], v[2], v[3]);
    func_0B3708(D_002F53A0, 0x21C, 0x21A);
    func_0B3228(D_002F53A0, 0x40602020, 0xFFB07050);
    for (i = n; i > 0; i--) {
        func_0B3308(D_002F53A0, 1, 1);
        e = D_002F54A0[i - 1];
        func_0B3AD0(D_002F53A0, e[1], e[2], i - 1, 0, 0, 0, e[3] == 3 ? 0xE : 0, 0xFFFFFFFF);
    }
    D_002F53A0[5] |= 0x14;
    func_0B34A0(D_002F53A0);
}
