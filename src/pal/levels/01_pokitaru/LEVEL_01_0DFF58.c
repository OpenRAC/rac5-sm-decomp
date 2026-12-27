/* RAC5 role
 * Symbol: func_0DFF58
 * Name: SpawnOrbitTrailSegment
 * Kind: descriptive
 * Subsystem: Effects / Trails
 * Confidence: high
 * Behavior: Spawns a line particle with both widths set to 25 times the supplied scale
 *   and a duration parameter of 0.05.
 * Evidence: func_0DF980 updates the orbit trail. The two equal widths go to func_0E4C48
 *   with the shared data D_00217E78.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x0E0E68
 */
extern char D_00217E78[];
extern void func_0E4C48(int first, void *third, void *data, void *second,
                         float f0, float f1, float f2, float f3,
                         float f4, float f5, float f6,
                         int fifth, int sixth, float f7,
                         int seventh, int eighth,
                         int ninth, void *original);

void func_0DFF58(void *first, void *second, void *third, float scale)
{
    float width = scale * 25.0f;
    func_0E4C48(1, third, D_00217E78, second,
                 0.05f, 0.0f, width, width, 0.05f, 0.0f, 1.0f,
                 1, 0x30, 0.0f, 1, 0, 0, first);
}
