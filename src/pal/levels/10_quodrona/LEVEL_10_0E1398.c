/* RAC5 role
 * Symbol: func_0E1398
 * Name: SpawnOrbitTrailSegment
 * Kind: descriptive
 * Subsystem: Effects / Trails
 * Confidence: high
 * Behavior: Spawns a line particle with both widths set to 25 times the supplied scale
 *   and a duration parameter of 0.05.
 * Evidence: func_0E0DC0 updates the orbit trail. The two equal widths go to func_0E6088
 *   with the shared data D_00220DF8.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x0E22A8
 */
extern char D_00220DF8[];
extern void func_0E6088(int first, void *third, void *data, void *second,
                         float f0, float f1, float f2, float f3,
                         float f4, float f5, float f6,
                         int fifth, int sixth, float f7,
                         int seventh, int eighth,
                         int ninth, void *original);

void func_0E1398(void *first, void *second, void *third, float scale)
{
    float width = scale * 25.0f;
    func_0E6088(1, third, D_00220DF8, second,
                 0.05f, 0.0f, width, width, 0.05f, 0.0f, 1.0f,
                 1, 0x30, 0.0f, 1, 0, 0, first);
}
