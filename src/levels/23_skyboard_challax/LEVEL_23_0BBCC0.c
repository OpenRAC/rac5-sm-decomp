/* RAC5 role
 * Symbol: func_0BBCC0
 * Name: DrawQueuedEntriesReversed
 * Kind: descriptive
 * Subsystem: HUD / Text draw
 * Confidence: medium
 * Behavior: Collects the queued entries into the list at D_002FAA20 when the
 *   matching count is under 0x2000, after a preparation call. It then sets up
 *   the draw context at D_002FA920 with a clear value, a rectangle, two
 *   setting pairs and two colours, and draws the entries from last to first,
 *   each with its index and a flag of 14 when its kind is 3. Finally it sets
 *   two bits in the context and finishes it.
 * Evidence: func_01A6F0 counts matching elements, func_01A7C8 gathers and
 *   sorts them, and func_0B0FD8 is called once per entry with two entry fields
 *   and the reversed index. func_0A5478 fills the rectangle passed to
 *   func_0B0C28. The meaning of the numeric settings is not established.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x0BBCC0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x0BBCC0 */
extern int D_002FA920[];
extern int *D_002FAA20[];
extern int D_001D3F04;

extern unsigned int func_01A6F0(int a, int b, int c);
extern void func_01A6B8(void);
extern int func_01A7C8(int **arr, int a, int b, int c);
extern int func_0B08B0(int *ctx, int a, int b, int c);
extern int func_0A5478(float f, int a, int *out);
extern int func_0B0C28(int *ctx, short a, short b, short c, short d);
extern int func_0B0C10(int *ctx, int a, int b);
extern int func_0B0730(int *ctx, int a, int b);
extern int func_0B0810(int *ctx, int a, int b);
extern int func_0B0FD8(int *ctx, int a, int b, int idx, int c, int d, int e, int f, unsigned int g);
extern int func_0B09A8(int *ctx);

void func_0BBCC0(void)
{
    int i;
    int n;
    int *e;
    int v[4];

    n = 0;
    if (func_01A6F0(-1, 0, 0) < 0x2000) {
        func_01A6B8();
        n = func_01A7C8(D_002FAA20, -1, 0, 0);
    }
    func_0B08B0(D_002FA920, D_001D3F04, 0x20800, 0);
    func_0A5478(0.0f, 0x215, v);
    func_0B0C28(D_002FA920, v[0], v[1], v[2], v[3]);
    func_0B0C10(D_002FA920, 0x21C, 0x21A);
    func_0B0730(D_002FA920, 0x40602020, 0xFFB07050);
    for (i = n; i > 0; i--) {
        func_0B0810(D_002FA920, 1, 1);
        e = D_002FAA20[i - 1];
        func_0B0FD8(D_002FA920, e[1], e[2], i - 1, 0, 0, 0, e[3] == 3 ? 0xE : 0, 0xFFFFFFFF);
    }
    D_002FA920[5] |= 0x14;
    func_0B09A8(D_002FA920);
}
