/* RAC5 role
 * Symbol: func_0317E0
 * Name: InitParticleContactQueue
 * Kind: descriptive
 * Subsystem: Particles / Update
 * Confidence: high
 * Behavior: Set up the shared particle contact queue with its storage immediately after
 *   the header.
 * Evidence: StartLevelSystems calls this initializer. func_02BC28 builds the header with
 *   value 0x200 and UpdateParticleSystem passes D_001E3C88 to its motion step.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x0318D0
 */
extern char D_001E3C88[];
extern void func_02BC28(void *, void *, int, int, int, int);

void func_0317E0(void)
{
    int v[2];

    v[0] = 2;
    v[1] = 1;
    func_02BC28(D_001E3C88, D_001E3C88 + 0x2c, 0x200, v[0], 4, 9);
}
