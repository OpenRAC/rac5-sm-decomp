/* RAC5 role
 * Symbol: func_0A1438
 * Name: LayoutMessageSlot
 * Kind: descriptive
 * Subsystem: HUD / Multiplayer messages
 * Confidence: medium
 * Behavior: Lays out one message slot. It asks for the size class of the
 *   slot text, selects two graphics and two rectangles for that class, and
 *   moves the left rectangle to the left edge and the right rectangle to the
 *   right edge of a reference rectangle.
 * Evidence: func_0A10F0 receives the text and returns 0, 1 or 2, and
 *   func_09C2F0 fills a rectangle from a layout id. func_0963F8 and
 *   func_0963D8 set one edge and shift the opposite edge by the same amount.
 *   The LEVEL_01 counterpart selects the same graphics without the edge
 *   alignment.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x0A1438; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x0A1438 */
typedef struct HudBounds {
    int x0, y0, x1, y1;
} HudBounds;

extern const char *D_0019D918[];
extern int D_0019D950[], D_0019D960[], D_0019D930[], D_0019D928[];
extern HudBounds D_002671F8[], D_00267218[];

extern int func_0A10F0(int index, const char *text);
extern int func_09C2F0(unsigned int id, HudBounds *bounds, float initial);
extern void func_0963F8(int *bounds, int left);
extern void func_0963D8(int *bounds, int right);

void func_0A1438(int index)
{
    HudBounds reference;
    int mode;

    D_0019D950[index] = 0;
    D_0019D960[index] = func_0A10F0(index, D_0019D918[index]);
    func_09C2F0(0x73, &reference, 0.0f);
    mode = D_0019D960[index];

    switch (mode) {
    case 0:
        D_0019D930[index] = 0x4a2;
        D_0019D928[index] = 0x49f;
        func_09C2F0(0x70, &D_002671F8[index], 0.0f);
        func_09C2F0(0x74, &D_00267218[index], 0.0f);
        break;
    case 1:
        D_0019D930[index] = 0x4a3;
        D_0019D928[index] = 0x4a0;
        func_09C2F0(0x71, &D_002671F8[index], 0.0f);
        func_09C2F0(0x75, &D_00267218[index], 0.0f);
        break;
    case 2:
    default:
        D_0019D930[index] = 0x4a4;
        D_0019D928[index] = 0x4a1;
        func_09C2F0(0x72, &D_002671F8[index], 0.0f);
        func_09C2F0(0x76, &D_00267218[index], 0.0f);
        break;
    }
    func_0963F8(&D_002671F8[index].x0, reference.x0);
    func_0963D8(&D_00267218[index].x0, reference.x1);
}
