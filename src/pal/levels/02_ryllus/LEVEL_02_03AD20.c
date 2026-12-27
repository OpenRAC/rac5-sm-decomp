/* RAC5 role
 * Symbol: func_03AD20
 * Name: InitParticleContactQueue
 * Kind: descriptive
 * Subsystem: Particles / Update
 * Confidence: high
 * Behavior: Set up the shared particle contact queue with its storage immediately after
 *   the header.
 * Evidence: StartLevelSystems calls this initializer. func_02EC48 builds the header with
 *   value 0x200 and UpdateParticleSystem passes D_0024C0D0 to its motion step.
 * Scope: SCES_550.19, LEVEL_02.REL + 0x03AE40
 */
extern char D_0024C0D0[];
extern void func_02EC48(void *, void *, int, int, int, int);

void func_03AD20(void)
{
    int v[2];

    v[0] = 2;
    v[1] = 1;
    func_02EC48(D_0024C0D0, D_0024C0D0 + 0x2c, 0x200, v[0], 4, 9);
}
