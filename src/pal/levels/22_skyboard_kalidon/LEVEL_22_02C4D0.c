/* RAC5 role
 * Symbol: func_02C4D0
 * Name: InitParticleContactQueue
 * Kind: descriptive
 * Subsystem: Particles / Update
 * Confidence: high
 * Behavior: Set up the shared particle contact queue with its storage immediately after
 *   the header.
 * Evidence: StartLevelSystems calls this initializer. func_028A18 builds the header with
 *   value 0x200 and UpdateParticleSystem passes D_001867C0 to its motion step.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x02C590
 */
extern char D_001867C0[];
extern void func_028A18(void *, void *, int, int, int, int);

void func_02C4D0(void)
{
    int v[2];

    v[0] = 2;
    v[1] = 1;
    func_028A18(D_001867C0, D_001867C0 + 0x2c, 0x200, v[0], 4, 9);
}
