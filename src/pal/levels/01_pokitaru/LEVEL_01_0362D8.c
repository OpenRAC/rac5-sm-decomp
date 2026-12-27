/* RAC5 role
 * Symbol: func_0362D8
 * Name: InitParticleContactQueue
 * Kind: descriptive
 * Subsystem: Particles / Update
 * Confidence: high
 * Behavior: Set up the shared particle contact queue with its storage immediately after
 *   the header.
 * Evidence: StartLevelSystems calls this initializer. func_02E488 builds the header with
 *   value 0x200 and UpdateParticleSystem passes D_00234BC0 to its motion step.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x0363F8
 */
extern char D_00234BC0[];
extern void func_02E488(void *, void *, int, int, int, int);

void func_0362D8(void)
{
    int v[2];

    v[0] = 2;
    v[1] = 1;
    func_02E488(D_00234BC0, D_00234BC0 + 0x2c, 0x200, v[0], 4, 9);
}
