/* RAC5 role
 * Symbol: func_02CAE0
 * Name: InitParticleContactQueue
 * Kind: descriptive
 * Subsystem: Particles / Update
 * Confidence: high
 * Behavior: Set up the shared particle contact queue with its storage immediately after
 *   the header.
 * Evidence: StartLevelSystems calls this initializer. func_028988 builds the header with
 *   value 0x200 and UpdateParticleSystem passes D_0013B488 to its motion step.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x02CB70
 */
extern char D_0013B488[];
extern void func_028988(void *, void *, int, int, int, int);

void func_02CAE0(void)
{
    int v[2];

    v[0] = 2;
    v[1] = 1;
    func_028988(D_0013B488, D_0013B488 + 0x2c, 0x200, v[0], 4, 9);
}
