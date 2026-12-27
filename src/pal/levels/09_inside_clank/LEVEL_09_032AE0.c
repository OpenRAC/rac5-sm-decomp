/* RAC5 role
 * Symbol: func_032AE0
 * Name: InitParticleContactQueue
 * Kind: descriptive
 * Subsystem: Particles / Update
 * Confidence: high
 * Behavior: Set up the shared particle contact queue with its storage immediately after
 *   the header.
 * Evidence: StartLevelSystems calls this initializer. func_02D2E8 builds the header with
 *   value 0x200 and UpdateParticleSystem passes D_0021C340 to its motion step.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x032C00
 */
extern char D_0021C340[];
extern void func_02D2E8(void *, void *, int, int, int, int);

void func_032AE0(void)
{
    int v[2];

    v[0] = 2;
    v[1] = 1;
    func_02D2E8(D_0021C340, D_0021C340 + 0x2c, 0x200, v[0], 4, 9);
}
