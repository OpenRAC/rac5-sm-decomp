/* RAC5 role
 * Symbol: func_037920
 * Name: InitParticleContactQueue
 * Kind: descriptive
 * Subsystem: Particles / Update
 * Confidence: high
 * Behavior: Set up the shared particle contact queue with its storage immediately after
 *   the header.
 * Evidence: StartLevelSystems calls this initializer. func_02E128 builds the header with
 *   value 0x200 and UpdateParticleSystem passes D_0024F3D0 to its motion step.
 * Scope: SCES_550.19, LEVEL_04.REL + 0x037A40
 */
extern char D_0024F3D0[];
extern void func_02E128(void *, void *, int, int, int, int);

void func_037920(void)
{
    int v[2];

    v[0] = 2;
    v[1] = 1;
    func_02E128(D_0024F3D0, D_0024F3D0 + 0x2c, 0x200, v[0], 4, 9);
}
