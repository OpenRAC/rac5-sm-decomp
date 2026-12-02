/* LEVEL_16:0x0A1F58 retained candidate.
 * GNU EE trial reproduces all 500 bytes in LEVEL_16. The strict links
 * for the other four placements first differ at +0x04 or +0x0C.
 * Review the local code and data bindings before using this in the build.
 */
/* LEVEL_16:0x0A1F58. Refreshes the score-slot display and aligns the
 * two overlay bounds to the reference bounds. The LEVEL_01:0x0B3580
 * form selects the same overlays without the multiplayer alignment.
 */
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
