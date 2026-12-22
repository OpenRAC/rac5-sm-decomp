/* RAC5 role
 * Symbol: func_0A0F50
 * Name: LayoutMessageSlot
 * Kind: descriptive
 * Subsystem: HUD / Multiplayer messages
 * Confidence: medium
 * Behavior: Lays out one message slot. It asks for the size class of the
 *   slot text, selects two graphics and two rectangles for that class, and
 *   moves the left rectangle to the left edge and the right rectangle to the
 *   right edge of a reference rectangle.
 * Evidence: func_0A0C08 receives the text and returns 0, 1 or 2, and
 *   func_09BE08 fills a rectangle from a layout id. func_095F10 and
 *   func_095EF0 set one edge and shift the opposite edge by the same amount.
 *   The LEVEL_01 counterpart selects the same graphics without the edge
 *   alignment.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x0A0F50; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x0A0F50 */
typedef struct HudBounds {
    int x0, y0, x1, y1;
} HudBounds;

extern const char *D_001AB798[];
extern int D_001AB7D0[], D_001AB7E0[], D_001AB7B0[], D_001AB7A8[];
extern HudBounds D_00276278[], D_00276298[];

extern int func_0A0C08(int index, const char *text);
extern int func_09BE08(unsigned int id, HudBounds *bounds, float initial);
extern void func_095F10(int *bounds, int left);
extern void func_095EF0(int *bounds, int right);

void func_0A0F50(int index)
{
    HudBounds reference;
    int mode;

    D_001AB7D0[index] = 0;
    D_001AB7E0[index] = func_0A0C08(index, D_001AB798[index]);
    func_09BE08(0x73, &reference, 0.0f);
    mode = D_001AB7E0[index];

    switch (mode) {
    case 0:
        D_001AB7B0[index] = 0x4a2;
        D_001AB7A8[index] = 0x49f;
        func_09BE08(0x70, &D_00276278[index], 0.0f);
        func_09BE08(0x74, &D_00276298[index], 0.0f);
        break;
    case 1:
        D_001AB7B0[index] = 0x4a3;
        D_001AB7A8[index] = 0x4a0;
        func_09BE08(0x71, &D_00276278[index], 0.0f);
        func_09BE08(0x75, &D_00276298[index], 0.0f);
        break;
    case 2:
    default:
        D_001AB7B0[index] = 0x4a4;
        D_001AB7A8[index] = 0x4a1;
        func_09BE08(0x72, &D_00276278[index], 0.0f);
        func_09BE08(0x76, &D_00276298[index], 0.0f);
        break;
    }
    func_095F10(&D_00276278[index].x0, reference.x0);
    func_095EF0(&D_00276298[index].x0, reference.x1);
}
