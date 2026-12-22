/* RAC5 role
 * Symbol: func_0A5568
 * Name: DrawQueuedEntriesReversed
 * Kind: descriptive
 * Subsystem: HUD / Text draw
 * Confidence: medium
 * Behavior: Collects the queued entries into the list at D_00240E20 when the
 *   matching count is under 0x2000, after a preparation call. It then sets up
 *   the draw context at D_00240D20 with a clear value, a rectangle, two
 *   setting pairs and two colours, and draws the entries from last to first,
 *   each with its index and a flag of 14 when its kind is 3. Finally it sets
 *   two bits in the context and finishes it.
 * Evidence: func_017DC8 counts matching elements, func_017EA0 gathers and
 *   sorts them, and func_09A888 is called once per entry with two entry fields
 *   and the reversed index. func_08EFD0 fills the rectangle passed to
 *   func_09A4D8. The meaning of the numeric settings is not established.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0A5568; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_15.REL:0x0A5568 */
extern int D_00240D20[];
extern int *D_00240E20[];
extern int D_00155784;

extern unsigned int func_017DC8(int a, int b, int c);
extern void func_017D90(void);
extern int func_017EA0(int **arr, int a, int b, int c);
extern int func_09A160(int *ctx, int a, int b, int c);
extern int func_08EFD0(float f, int a, int *out);
extern int func_09A4D8(int *ctx, short a, short b, short c, short d);
extern int func_09A4C0(int *ctx, int a, int b);
extern int func_099FE0(int *ctx, int a, int b);
extern int func_09A0C0(int *ctx, int a, int b);
extern int func_09A888(int *ctx, int a, int b, int idx, int c, int d, int e, int f, unsigned int g);
extern int func_09A258(int *ctx);

void func_0A5568(void)
{
    int i;
    int n;
    int *e;
    int v[4];

    n = 0;
    if (func_017DC8(-1, 0, 0) < 0x2000) {
        func_017D90();
        n = func_017EA0(D_00240E20, -1, 0, 0);
    }
    func_09A160(D_00240D20, D_00155784, 0x20800, 0);
    func_08EFD0(0.0f, 0x215, v);
    func_09A4D8(D_00240D20, v[0], v[1], v[2], v[3]);
    func_09A4C0(D_00240D20, 0x21C, 0x21A);
    func_099FE0(D_00240D20, 0x40602020, 0xFFB07050);
    for (i = n; i > 0; i--) {
        func_09A0C0(D_00240D20, 1, 1);
        e = D_00240E20[i - 1];
        func_09A888(D_00240D20, e[1], e[2], i - 1, 0, 0, 0, e[3] == 3 ? 0xE : 0, 0xFFFFFFFF);
    }
    D_00240D20[5] |= 0x14;
    func_09A258(D_00240D20);
}
