/* RAC5 role
 * Symbol: func_0C21D0
 * Name: DrawQueuedEntriesReversed
 * Kind: descriptive
 * Subsystem: HUD / Text draw
 * Confidence: medium
 * Behavior: Collects the queued entries into the list at D_00310D60 when the
 *   matching count is under 0x2000, after a preparation call. It then sets up
 *   the draw context at D_00310C60 with a clear value, a rectangle, two
 *   setting pairs and two colours, and draws the entries from last to first,
 *   each with its index and a flag of 14 when its kind is 3. Finally it sets
 *   two bits in the context and finishes it.
 * Evidence: func_01AFD0 counts matching elements, func_01B0A8 gathers and
 *   sorts them, and func_0B74F0 is called once per entry with two entry fields
 *   and the reversed index. func_0AB9B8 fills the rectangle passed to
 *   func_0B7140. The meaning of the numeric settings is not established.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x0C21D0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x0C21D0 */
extern int D_00310C60[];
extern int *D_00310D60[];
extern int D_001EA904;

extern unsigned int func_01AFD0(int a, int b, int c);
extern void func_01AF98(void);
extern int func_01B0A8(int **arr, int a, int b, int c);
extern int func_0B6DC8(int *ctx, int a, int b, int c);
extern int func_0AB9B8(float f, int a, int *out);
extern int func_0B7140(int *ctx, short a, short b, short c, short d);
extern int func_0B7128(int *ctx, int a, int b);
extern int func_0B6C48(int *ctx, int a, int b);
extern int func_0B6D28(int *ctx, int a, int b);
extern int func_0B74F0(int *ctx, int a, int b, int idx, int c, int d, int e, int f, unsigned int g);
extern int func_0B6EC0(int *ctx);

void func_0C21D0(void)
{
    int i;
    int n;
    int *e;
    int v[4];

    n = 0;
    if (func_01AFD0(-1, 0, 0) < 0x2000) {
        func_01AF98();
        n = func_01B0A8(D_00310D60, -1, 0, 0);
    }
    func_0B6DC8(D_00310C60, D_001EA904, 0x20800, 0);
    func_0AB9B8(0.0f, 0x215, v);
    func_0B7140(D_00310C60, v[0], v[1], v[2], v[3]);
    func_0B7128(D_00310C60, 0x21C, 0x21A);
    func_0B6C48(D_00310C60, 0x40602020, 0xFFB07050);
    for (i = n; i > 0; i--) {
        func_0B6D28(D_00310C60, 1, 1);
        e = D_00310D60[i - 1];
        func_0B74F0(D_00310C60, e[1], e[2], i - 1, 0, 0, 0, e[3] == 3 ? 0xE : 0, 0xFFFFFFFF);
    }
    D_00310C60[5] |= 0x14;
    func_0B6EC0(D_00310C60);
}
