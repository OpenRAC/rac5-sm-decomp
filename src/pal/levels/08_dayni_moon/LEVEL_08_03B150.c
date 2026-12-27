/* RAC5 role
 * Symbol: func_03B150
 * Name: InitParticleContactQueue
 * Kind: descriptive
 * Subsystem: Particles / Update
 * Confidence: high
 * Behavior: Set up the shared particle contact queue with its storage immediately after
 *   the header.
 * Evidence: StartLevelSystems calls this initializer. func_02EC00 builds the header with
 *   value 0x200 and UpdateParticleSystem passes D_00283E50 to its motion step.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x03B270
 */
extern char D_00283E50[];
extern void func_02EC00(void *, void *, int, int, int, int);

void func_03B150(void)
{
    int v[2];

    v[0] = 2;
    v[1] = 1;
    func_02EC00(D_00283E50, D_00283E50 + 0x2c, 0x200, v[0], 4, 9);
}
