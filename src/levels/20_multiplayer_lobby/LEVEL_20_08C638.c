/* RAC5 role
 * Symbol: func_08C638
 * Name: LayoutMessageSlot
 * Kind: descriptive
 * Subsystem: HUD / Multiplayer messages
 * Confidence: medium
 * Behavior: Lays out one message slot. It asks for the size class of the
 *   slot text, selects two graphics and two rectangles for that class, and
 *   moves the left rectangle to the left edge and the right rectangle to the
 *   right edge of a reference rectangle.
 * Evidence: func_08C2F0 receives the text and returns 0, 1 or 2, and
 *   func_0874F0 fills a rectangle from a layout id. func_0815F8 and
 *   func_0815D8 set one edge and shift the opposite edge by the same amount.
 *   The LEVEL_01 counterpart selects the same graphics without the edge
 *   alignment.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x08C638; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x08C638 */
typedef struct HudBounds {
    int x0, y0, x1, y1;
} HudBounds;

extern const char *D_0010C9F8[];
extern int D_0010CA30[], D_0010CA40[], D_0010CA10[], D_0010CA08[];
extern HudBounds D_00199738[], D_00199758[];

extern int func_08C2F0(int index, const char *text);
extern int func_0874F0(unsigned int id, HudBounds *bounds, float initial);
extern void func_0815F8(int *bounds, int left);
extern void func_0815D8(int *bounds, int right);

void func_08C638(int index)
{
    HudBounds reference;
    int mode;

    D_0010CA30[index] = 0;
    D_0010CA40[index] = func_08C2F0(index, D_0010C9F8[index]);
    func_0874F0(0x73, &reference, 0.0f);
    mode = D_0010CA40[index];

    switch (mode) {
    case 0:
        D_0010CA10[index] = 0x4a2;
        D_0010CA08[index] = 0x49f;
        func_0874F0(0x70, &D_00199738[index], 0.0f);
        func_0874F0(0x74, &D_00199758[index], 0.0f);
        break;
    case 1:
        D_0010CA10[index] = 0x4a3;
        D_0010CA08[index] = 0x4a0;
        func_0874F0(0x71, &D_00199738[index], 0.0f);
        func_0874F0(0x75, &D_00199758[index], 0.0f);
        break;
    case 2:
    default:
        D_0010CA10[index] = 0x4a4;
        D_0010CA08[index] = 0x4a1;
        func_0874F0(0x72, &D_00199738[index], 0.0f);
        func_0874F0(0x76, &D_00199758[index], 0.0f);
        break;
    }
    func_0815F8(&D_00199738[index].x0, reference.x0);
    func_0815D8(&D_00199758[index].x0, reference.x1);
}
