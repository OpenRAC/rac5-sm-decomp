/* RAC5 role
 * Symbol: func_0CFE48
 * Name: DrawQueuedEntriesReversed
 * Kind: descriptive
 * Subsystem: HUD / Text draw
 * Confidence: medium
 * Behavior: Collects the queued entries into the list at D_00378860 when the
 *   matching count is under 0x2000, after a preparation call. It then sets up
 *   the draw context at D_00378760 with a clear value, a rectangle, two
 *   setting pairs and two colours, and draws the entries from last to first,
 *   each with its index and a flag of 14 when its kind is 3. Finally it sets
 *   two bits in the context and finishes it.
 * Evidence: func_01C558 counts matching elements, func_01C630 gathers and
 *   sorts them, and func_0C5130 is called once per entry with two entry fields
 *   and the reversed index. func_0B9040 fills the rectangle passed to
 *   func_0C4D80. The meaning of the numeric settings is not established.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x0CFE48; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x0CFE48 */
extern int D_00378760[];
extern int *D_00378860[];
extern int D_002499C4;

extern unsigned int func_01C558(int a, int b, int c);
extern void func_01C520(void);
extern int func_01C630(int **arr, int a, int b, int c);
extern int func_0C4A08(int *ctx, int a, int b, int c);
extern int func_0B9040(float f, int a, int *out);
extern int func_0C4D80(int *ctx, short a, short b, short c, short d);
extern int func_0C4D68(int *ctx, int a, int b);
extern int func_0C4888(int *ctx, int a, int b);
extern int func_0C4968(int *ctx, int a, int b);
extern int func_0C5130(int *ctx, int a, int b, int idx, int c, int d, int e, int f, unsigned int g);
extern int func_0C4B00(int *ctx);

void func_0CFE48(void)
{
    int i;
    int n;
    int *e;
    int v[4];

    n = 0;
    if (func_01C558(-1, 0, 0) < 0x2000) {
        func_01C520();
        n = func_01C630(D_00378860, -1, 0, 0);
    }
    func_0C4A08(D_00378760, D_002499C4, 0x20800, 0);
    func_0B9040(0.0f, 0x215, v);
    func_0C4D80(D_00378760, v[0], v[1], v[2], v[3]);
    func_0C4D68(D_00378760, 0x21C, 0x21A);
    func_0C4888(D_00378760, 0x40602020, 0xFFB07050);
    for (i = n; i > 0; i--) {
        func_0C4968(D_00378760, 1, 1);
        e = D_00378860[i - 1];
        func_0C5130(D_00378760, e[1], e[2], i - 1, 0, 0, 0, e[3] == 3 ? 0xE : 0, 0xFFFFFFFF);
    }
    D_00378760[5] |= 0x14;
    func_0C4B00(D_00378760);
}
