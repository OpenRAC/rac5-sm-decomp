/* RAC5 role
 * Symbol: func_0BF820
 * Name: DrawQueuedEntriesReversed
 * Kind: descriptive
 * Subsystem: HUD / Text draw
 * Confidence: medium
 * Behavior: Collects the queued entries into the list at D_00316360 when the
 *   matching count is under 0x2000, after a preparation call. It then sets up
 *   the draw context at D_00316260 with a clear value, a rectangle, two
 *   setting pairs and two colours, and draws the entries from last to first,
 *   each with its index and a flag of 14 when its kind is 3. Finally it sets
 *   two bits in the context and finishes it.
 * Evidence: func_01A3E0 counts matching elements, func_01A4B8 gathers and
 *   sorts them, and func_0B4B40 is called once per entry with two entry fields
 *   and the reversed index. func_0A8ED8 fills the rectangle passed to
 *   func_0B4790. The meaning of the numeric settings is not established.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x0BF820; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x0BF820 */
extern int D_00316260[];
extern int *D_00316360[];
extern int D_001EFA04;

extern unsigned int func_01A3E0(int a, int b, int c);
extern void func_01A3A8(void);
extern int func_01A4B8(int **arr, int a, int b, int c);
extern int func_0B4418(int *ctx, int a, int b, int c);
extern int func_0A8ED8(float f, int a, int *out);
extern int func_0B4790(int *ctx, short a, short b, short c, short d);
extern int func_0B4778(int *ctx, int a, int b);
extern int func_0B4298(int *ctx, int a, int b);
extern int func_0B4378(int *ctx, int a, int b);
extern int func_0B4B40(int *ctx, int a, int b, int idx, int c, int d, int e, int f, unsigned int g);
extern int func_0B4510(int *ctx);

void func_0BF820(void)
{
    int i;
    int n;
    int *e;
    int v[4];

    n = 0;
    if (func_01A3E0(-1, 0, 0) < 0x2000) {
        func_01A3A8();
        n = func_01A4B8(D_00316360, -1, 0, 0);
    }
    func_0B4418(D_00316260, D_001EFA04, 0x20800, 0);
    func_0A8ED8(0.0f, 0x215, v);
    func_0B4790(D_00316260, v[0], v[1], v[2], v[3]);
    func_0B4778(D_00316260, 0x21C, 0x21A);
    func_0B4298(D_00316260, 0x40602020, 0xFFB07050);
    for (i = n; i > 0; i--) {
        func_0B4378(D_00316260, 1, 1);
        e = D_00316360[i - 1];
        func_0B4B40(D_00316260, e[1], e[2], i - 1, 0, 0, 0, e[3] == 3 ? 0xE : 0, 0xFFFFFFFF);
    }
    D_00316260[5] |= 0x14;
    func_0B4510(D_00316260);
}
