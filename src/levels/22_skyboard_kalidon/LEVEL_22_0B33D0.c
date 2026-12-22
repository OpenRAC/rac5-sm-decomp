/* RAC5 role
 * Symbol: func_0B33D0
 * Name: DrawQueuedEntriesReversed
 * Kind: descriptive
 * Subsystem: HUD / Text draw
 * Confidence: medium
 * Behavior: Collects the queued entries into the list at D_0027F1A0 when the
 *   matching count is under 0x2000, after a preparation call. It then sets up
 *   the draw context at D_0027F0A0 with a clear value, a rectangle, two
 *   setting pairs and two colours, and draws the entries from last to first,
 *   each with its index and a flag of 14 when its kind is 3. Finally it sets
 *   two bits in the context and finishes it.
 * Evidence: func_0181F8 counts matching elements, func_0182D0 gathers and
 *   sorts them, and func_0A86E8 is called once per entry with two entry fields
 *   and the reversed index. func_09CD18 fills the rectangle passed to
 *   func_0A8338. The meaning of the numeric settings is not established.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x0B33D0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x0B33D0 */
extern int D_0027F0A0[];
extern int *D_0027F1A0[];
extern int D_0015FE84;

extern unsigned int func_0181F8(int a, int b, int c);
extern void func_0181C0(void);
extern int func_0182D0(int **arr, int a, int b, int c);
extern int func_0A7FC0(int *ctx, int a, int b, int c);
extern int func_09CD18(float f, int a, int *out);
extern int func_0A8338(int *ctx, short a, short b, short c, short d);
extern int func_0A8320(int *ctx, int a, int b);
extern int func_0A7E40(int *ctx, int a, int b);
extern int func_0A7F20(int *ctx, int a, int b);
extern int func_0A86E8(int *ctx, int a, int b, int idx, int c, int d, int e, int f, unsigned int g);
extern int func_0A80B8(int *ctx);

void func_0B33D0(void)
{
    int i;
    int n;
    int *e;
    int v[4];

    n = 0;
    if (func_0181F8(-1, 0, 0) < 0x2000) {
        func_0181C0();
        n = func_0182D0(D_0027F1A0, -1, 0, 0);
    }
    func_0A7FC0(D_0027F0A0, D_0015FE84, 0x20800, 0);
    func_09CD18(0.0f, 0x215, v);
    func_0A8338(D_0027F0A0, v[0], v[1], v[2], v[3]);
    func_0A8320(D_0027F0A0, 0x21C, 0x21A);
    func_0A7E40(D_0027F0A0, 0x40602020, 0xFFB07050);
    for (i = n; i > 0; i--) {
        func_0A7F20(D_0027F0A0, 1, 1);
        e = D_0027F1A0[i - 1];
        func_0A86E8(D_0027F0A0, e[1], e[2], i - 1, 0, 0, 0, e[3] == 3 ? 0xE : 0, 0xFFFFFFFF);
    }
    D_0027F0A0[5] |= 0x14;
    func_0A80B8(D_0027F0A0);
}
