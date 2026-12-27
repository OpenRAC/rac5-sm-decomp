/* RAC5 role
 * Symbol: func_034518
 * Name: InitParticleContactQueue
 * Kind: descriptive
 * Subsystem: Particles / Update
 * Confidence: high
 * Behavior: Set up the shared particle contact queue with its storage immediately after
 *   the header.
 * Evidence: StartLevelSystems calls this initializer. func_02E278 builds the header with
 *   value 0x200 and UpdateParticleSystem passes D_0024FA40 to its motion step.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x034638
 */
extern char D_0024FA40[];
extern void func_02E278(void *, void *, int, int, int, int);

void func_034518(void)
{
    int v[2];

    v[0] = 2;
    v[1] = 1;
    func_02E278(D_0024FA40, D_0024FA40 + 0x2c, 0x200, v[0], 4, 9);
}
