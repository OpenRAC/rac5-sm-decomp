/* RAC5 role
 * Symbol: func_033FE8
 * Name: InitParticleContactQueue
 * Kind: descriptive
 * Subsystem: Particles / Update
 * Confidence: high
 * Behavior: Set up the shared particle contact queue with its storage immediately after
 *   the header.
 * Evidence: StartLevelSystems calls this initializer. func_02D140 builds the header with
 *   value 0x200 and UpdateParticleSystem passes D_002208C0 to its motion step.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x034108
 */
extern char D_002208C0[];
extern void func_02D140(void *, void *, int, int, int, int);

void func_033FE8(void)
{
    int v[2];

    v[0] = 2;
    v[1] = 1;
    func_02D140(D_002208C0, D_002208C0 + 0x2c, 0x200, v[0], 4, 9);
}
