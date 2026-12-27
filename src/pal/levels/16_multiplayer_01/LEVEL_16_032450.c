/* RAC5 role
 * Symbol: func_032450
 * Name: InitParticleContactQueue
 * Kind: descriptive
 * Subsystem: Particles / Update
 * Confidence: high
 * Behavior: Set up the shared particle contact queue with its storage immediately after
 *   the header.
 * Evidence: StartLevelSystems calls this initializer. func_02BE80 builds the header with
 *   value 0x200 and UpdateParticleSystem passes D_001E3B08 to its motion step.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x032540
 */
extern char D_001E3B08[];
extern void func_02BE80(void *, void *, int, int, int, int);

void func_032450(void)
{
    int v[2];

    v[0] = 2;
    v[1] = 1;
    func_02BE80(D_001E3B08, D_001E3B08 + 0x2c, 0x200, v[0], 4, 9);
}
