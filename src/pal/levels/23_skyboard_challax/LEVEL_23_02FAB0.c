/* RAC5 role
 * Symbol: func_02FAB0
 * Name: InitParticleContactQueue
 * Kind: descriptive
 * Subsystem: Particles / Update
 * Confidence: high
 * Behavior: Set up the shared particle contact queue with its storage immediately after
 *   the header.
 * Evidence: StartLevelSystems calls this initializer. func_02BFF8 builds the header with
 *   value 0x200 and UpdateParticleSystem passes D_00202040 to its motion step.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x02FB70
 */
extern char D_00202040[];
extern void func_02BFF8(void *, void *, int, int, int, int);

void func_02FAB0(void)
{
    int v[2];

    v[0] = 2;
    v[1] = 1;
    func_02BFF8(D_00202040, D_00202040 + 0x2c, 0x200, v[0], 4, 9);
}
