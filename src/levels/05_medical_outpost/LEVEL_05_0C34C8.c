/* RAC5 role
 * Symbol: func_0C34C8
 * Name: DrawQueuedEntriesReversed
 * Kind: descriptive
 * Subsystem: HUD / Text draw
 * Confidence: medium
 * Behavior: Collects the queued entries into the list at D_003154A0 when the
 *   matching count is under 0x2000, after a preparation call. It then sets up
 *   the draw context at D_003153A0 with a clear value, a rectangle, two
 *   setting pairs and two colours, and draws the entries from last to first,
 *   each with its index and a flag of 14 when its kind is 3. Finally it sets
 *   two bits in the context and finishes it.
 * Evidence: func_01B178 counts matching elements, func_01B250 gathers and
 *   sorts them, and func_0B87E8 is called once per entry with two entry fields
 *   and the reversed index. func_0ACCC8 fills the rectangle passed to
 *   func_0B8438. The meaning of the numeric settings is not established.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x0C34C8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x0C34C8 */
extern int D_003153A0[];
extern int *D_003154A0[];
extern int D_001EFE84;

extern unsigned int func_01B178(int a, int b, int c);
extern void func_01B140(void);
extern int func_01B250(int **arr, int a, int b, int c);
extern int func_0B80C0(int *ctx, int a, int b, int c);
extern int func_0ACCC8(float f, int a, int *out);
extern int func_0B8438(int *ctx, short a, short b, short c, short d);
extern int func_0B8420(int *ctx, int a, int b);
extern int func_0B7F40(int *ctx, int a, int b);
extern int func_0B8020(int *ctx, int a, int b);
extern int func_0B87E8(int *ctx, int a, int b, int idx, int c, int d, int e, int f, unsigned int g);
extern int func_0B81B8(int *ctx);

void func_0C34C8(void)
{
    int i;
    int n;
    int *e;
    int v[4];

    n = 0;
    if (func_01B178(-1, 0, 0) < 0x2000) {
        func_01B140();
        n = func_01B250(D_003154A0, -1, 0, 0);
    }
    func_0B80C0(D_003153A0, D_001EFE84, 0x20800, 0);
    func_0ACCC8(0.0f, 0x215, v);
    func_0B8438(D_003153A0, v[0], v[1], v[2], v[3]);
    func_0B8420(D_003153A0, 0x21C, 0x21A);
    func_0B7F40(D_003153A0, 0x40602020, 0xFFB07050);
    for (i = n; i > 0; i--) {
        func_0B8020(D_003153A0, 1, 1);
        e = D_003154A0[i - 1];
        func_0B87E8(D_003153A0, e[1], e[2], i - 1, 0, 0, 0, e[3] == 3 ? 0xE : 0, 0xFFFFFFFF);
    }
    D_003153A0[5] |= 0x14;
    func_0B81B8(D_003153A0);
}
