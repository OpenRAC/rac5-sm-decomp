/* RAC5 role
 * Symbol: func_02BCB8
 * Name: InitParticleContactQueue
 * Kind: descriptive
 * Subsystem: Particles / Update
 * Confidence: high
 * Behavior: Set up the shared particle contact queue with its storage immediately after
 *   the header.
 * Evidence: StartLevelSystems calls this initializer. func_027BF8 builds the header with
 *   value 0x200 and UpdateParticleSystem passes D_0017CD40 to its motion step.
 * Scope: SCES_550.19, LEVEL_21.REL + 0x02BD48
 */
extern char D_0017CD40[];
extern void func_027BF8(void *, void *, int, int, int, int);

void func_02BCB8(void)
{
    int v[2];

    v[0] = 2;
    v[1] = 1;
    func_027BF8(D_0017CD40, D_0017CD40 + 0x2c, 0x200, v[0], 4, 9);
}
