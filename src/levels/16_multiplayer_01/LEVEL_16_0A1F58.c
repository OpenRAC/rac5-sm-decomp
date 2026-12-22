/* RAC5 role
 * Symbol: func_0A1F58
 * Name: LayoutMessageSlot
 * Kind: descriptive
 * Subsystem: HUD / Multiplayer messages
 * Confidence: medium
 * Behavior: Lays out one message slot. It asks for the size class of the
 *   slot text, selects two graphics and two rectangles for that class, and
 *   moves the left rectangle to the left edge and the right rectangle to the
 *   right edge of a reference rectangle.
 * Evidence: func_0A1BF8 receives the text and returns 0, 1 or 2, and
 *   func_09CDF8 fills a rectangle from a layout id. func_096F00 and
 *   func_096EE0 set one edge and shift the opposite edge by the same amount.
 *   The LEVEL_01 counterpart selects the same graphics without the edge
 *   alignment.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x0A1F58; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x0A1F58 */
typedef struct HudBounds {
    int x0, y0, x1, y1;
} HudBounds;

extern const char *D_001AA318[];
extern int D_001AA350[], D_001AA360[], D_001AA330[], D_001AA328[];
extern HudBounds D_00275EF8[], D_00275F18[];

extern int func_0A1BF8(int index, const char *text);
extern int func_09CDF8(unsigned int id, HudBounds *bounds, float initial);
extern void func_096F00(int *bounds, int left);
extern void func_096EE0(int *bounds, int right);

void func_0A1F58(int index)
{
    HudBounds reference;
    int mode;

    D_001AA350[index] = 0;
    D_001AA360[index] = func_0A1BF8(index, D_001AA318[index]);
    func_09CDF8(0x73, &reference, 0.0f);
    mode = D_001AA360[index];

    switch (mode) {
    case 0:
        D_001AA330[index] = 0x4a2;
        D_001AA328[index] = 0x49f;
        func_09CDF8(0x70, &D_00275EF8[index], 0.0f);
        func_09CDF8(0x74, &D_00275F18[index], 0.0f);
        break;
    case 1:
        D_001AA330[index] = 0x4a3;
        D_001AA328[index] = 0x4a0;
        func_09CDF8(0x71, &D_00275EF8[index], 0.0f);
        func_09CDF8(0x75, &D_00275F18[index], 0.0f);
        break;
    case 2:
    default:
        D_001AA330[index] = 0x4a4;
        D_001AA328[index] = 0x4a1;
        func_09CDF8(0x72, &D_00275EF8[index], 0.0f);
        func_09CDF8(0x76, &D_00275F18[index], 0.0f);
        break;
    }
    func_096F00(&D_00275EF8[index].x0, reference.x0);
    func_096EE0(&D_00275F18[index].x0, reference.x1);
}
