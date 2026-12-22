/* RAC5 role
 * Symbol: func_0B3D08
 * Name: DrawQueuedEntriesReversed
 * Kind: descriptive
 * Subsystem: HUD / Text draw
 * Confidence: medium
 * Behavior: Collects the queued entries into the list at D_002776A0 when the
 *   matching count is under 0x2000, after a preparation call. It then sets up
 *   the draw context at D_002775A0 with a clear value, a rectangle, two
 *   setting pairs and two colours, and draws the entries from last to first,
 *   each with its index and a flag of 14 when its kind is 3. Finally it sets
 *   two bits in the context and finishes it.
 * Evidence: func_019F50 counts matching elements, func_01A028 gathers and
 *   sorts them, and func_0A8B68 is called once per entry with two entry fields
 *   and the reversed index. func_09C688 fills the rectangle passed to
 *   func_0A87B8. The meaning of the numeric settings is not established.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x0B3D08; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x0B3D08 */
extern int D_002775A0[];
extern int *D_002776A0[];
extern int D_001AFCFC;

extern unsigned int func_019F50(int a, int b, int c);
extern void func_019F18(void);
extern int func_01A028(int **arr, int a, int b, int c);
extern int func_0A8440(int *ctx, int a, int b, int c);
extern int func_09C688(float f, int a, int *out);
extern int func_0A87B8(int *ctx, short a, short b, short c, short d);
extern int func_0A87A0(int *ctx, int a, int b);
extern int func_0A82C0(int *ctx, int a, int b);
extern int func_0A83A0(int *ctx, int a, int b);
extern int func_0A8B68(int *ctx, int a, int b, int idx, int c, int d, int e, int f, unsigned int g);
extern int func_0A8538(int *ctx);

void func_0B3D08(void)
{
    int i;
    int n;
    int *e;
    int v[4];

    n = 0;
    if (func_019F50(-1, 0, 0) < 0x2000) {
        func_019F18();
        n = func_01A028(D_002776A0, -1, 0, 0);
    }
    func_0A8440(D_002775A0, D_001AFCFC, 0x20800, 0);
    func_09C688(0.0f, 0x215, v);
    func_0A87B8(D_002775A0, v[0], v[1], v[2], v[3]);
    func_0A87A0(D_002775A0, 0x21C, 0x21A);
    func_0A82C0(D_002775A0, 0x40602020, 0xFFB07050);
    for (i = n; i > 0; i--) {
        func_0A83A0(D_002775A0, 1, 1);
        e = D_002776A0[i - 1];
        func_0A8B68(D_002775A0, e[1], e[2], i - 1, 0, 0, 0, e[3] == 3 ? 0xE : 0, 0xFFFFFFFF);
    }
    D_002775A0[5] |= 0x14;
    func_0A8538(D_002775A0);
}
