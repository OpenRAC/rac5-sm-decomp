/* RAC5 role
 * Symbol: func_09E960
 * Name: DrawQueuedEntriesReversed
 * Kind: descriptive
 * Subsystem: HUD / Text draw
 * Confidence: medium
 * Behavior: Collects the queued entries into the list at D_0019AD60 when the
 *   matching count is under 0x2000, after a preparation call. It then sets up
 *   the draw context at D_0019AC60 with a clear value, a rectangle, two
 *   setting pairs and two colours, and draws the entries from last to first,
 *   each with its index and a flag of 14 when its kind is 3. Finally it sets
 *   two bits in the context and finishes it.
 * Evidence: func_018008 counts matching elements, func_0180E0 gathers and
 *   sorts them, and func_0937C0 is called once per entry with two entry fields
 *   and the reversed index. func_0874F0 fills the rectangle passed to
 *   func_093410. The meaning of the numeric settings is not established.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x09E960; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x09E960 */
extern int D_0019AC60[];
extern int *D_0019AD60[];
extern int D_0011125C;

extern unsigned int func_018008(int a, int b, int c);
extern void func_017FD0(void);
extern int func_0180E0(int **arr, int a, int b, int c);
extern int func_093098(int *ctx, int a, int b, int c);
extern int func_0874F0(float f, int a, int *out);
extern int func_093410(int *ctx, short a, short b, short c, short d);
extern int func_0933F8(int *ctx, int a, int b);
extern int func_092F18(int *ctx, int a, int b);
extern int func_092FF8(int *ctx, int a, int b);
extern int func_0937C0(int *ctx, int a, int b, int idx, int c, int d, int e, int f, unsigned int g);
extern int func_093190(int *ctx);

void func_09E960(void)
{
    int i;
    int n;
    int *e;
    int v[4];

    n = 0;
    if (func_018008(-1, 0, 0) < 0x2000) {
        func_017FD0();
        n = func_0180E0(D_0019AD60, -1, 0, 0);
    }
    func_093098(D_0019AC60, D_0011125C, 0x20800, 0);
    func_0874F0(0.0f, 0x215, v);
    func_093410(D_0019AC60, v[0], v[1], v[2], v[3]);
    func_0933F8(D_0019AC60, 0x21C, 0x21A);
    func_092F18(D_0019AC60, 0x40602020, 0xFFB07050);
    for (i = n; i > 0; i--) {
        func_092FF8(D_0019AC60, 1, 1);
        e = D_0019AD60[i - 1];
        func_0937C0(D_0019AC60, e[1], e[2], i - 1, 0, 0, 0, e[3] == 3 ? 0xE : 0, 0xFFFFFFFF);
    }
    D_0019AC60[5] |= 0x14;
    func_093190(D_0019AC60);
}
