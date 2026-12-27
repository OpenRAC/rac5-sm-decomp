/* RAC5 role
 * Symbol: func_032D28
 * Name: InitParticleContactQueue
 * Kind: descriptive
 * Subsystem: Particles / Update
 * Confidence: high
 * Behavior: Set up the shared particle contact queue with its storage immediately after
 *   the header.
 * Evidence: StartLevelSystems calls this initializer. func_02C868 builds the header with
 *   value 0x200 and UpdateParticleSystem passes D_00221940 to its motion step.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x032E48
 */
extern char D_00221940[];
extern void func_02C868(void *, void *, int, int, int, int);

void func_032D28(void)
{
    int v[2];

    v[0] = 2;
    v[1] = 1;
    func_02C868(D_00221940, D_00221940 + 0x2c, 0x200, v[0], 4, 9);
}
