/* RAC5 role
 * Symbol: func_0CA738
 * Name: DrawQueuedEntriesReversed
 * Kind: descriptive
 * Subsystem: HUD / Text draw
 * Confidence: medium
 * Behavior: Collects the queued entries into the list at D_00343DE0 when the
 *   matching count is under 0x2000, after a preparation call. It then sets up
 *   the draw context at D_00343CE0 with a clear value, a rectangle, two
 *   setting pairs and two colours, and draws the entries from last to first,
 *   each with its index and a flag of 14 when its kind is 3. Finally it sets
 *   two bits in the context and finishes it.
 * Evidence: func_01B860 counts matching elements, func_01B938 gathers and
 *   sorts them, and func_0BFA20 is called once per entry with two entry fields
 *   and the reversed index. func_0B3958 fills the rectangle passed to
 *   func_0BF670. The meaning of the numeric settings is not established.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x0CA738; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x0CA738 */
extern int D_00343CE0[];
extern int *D_00343DE0[];
extern int D_00219FC4;

extern unsigned int func_01B860(int a, int b, int c);
extern void func_01B828(void);
extern int func_01B938(int **arr, int a, int b, int c);
extern int func_0BF2F8(int *ctx, int a, int b, int c);
extern int func_0B3958(float f, int a, int *out);
extern int func_0BF670(int *ctx, short a, short b, short c, short d);
extern int func_0BF658(int *ctx, int a, int b);
extern int func_0BF178(int *ctx, int a, int b);
extern int func_0BF258(int *ctx, int a, int b);
extern int func_0BFA20(int *ctx, int a, int b, int idx, int c, int d, int e, int f, unsigned int g);
extern int func_0BF3F0(int *ctx);

void func_0CA738(void)
{
    int i;
    int n;
    int *e;
    int v[4];

    n = 0;
    if (func_01B860(-1, 0, 0) < 0x2000) {
        func_01B828();
        n = func_01B938(D_00343DE0, -1, 0, 0);
    }
    func_0BF2F8(D_00343CE0, D_00219FC4, 0x20800, 0);
    func_0B3958(0.0f, 0x215, v);
    func_0BF670(D_00343CE0, v[0], v[1], v[2], v[3]);
    func_0BF658(D_00343CE0, 0x21C, 0x21A);
    func_0BF178(D_00343CE0, 0x40602020, 0xFFB07050);
    for (i = n; i > 0; i--) {
        func_0BF258(D_00343CE0, 1, 1);
        e = D_00343DE0[i - 1];
        func_0BFA20(D_00343CE0, e[1], e[2], i - 1, 0, 0, 0, e[3] == 3 ? 0xE : 0, 0xFFFFFFFF);
    }
    D_00343CE0[5] |= 0x14;
    func_0BF3F0(D_00343CE0);
}
