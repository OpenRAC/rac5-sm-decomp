/* RAC5 role
 * Symbol: func_02F678
 * Name: InitParticleContactQueue
 * Kind: descriptive
 * Subsystem: Particles / Update
 * Confidence: high
 * Behavior: Set up the shared particle contact queue with its storage immediately after
 *   the header.
 * Evidence: StartLevelSystems calls this initializer. func_02B9C8 builds the header with
 *   value 0x200 and UpdateParticleSystem passes D_00200AC0 to its motion step.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x02F738
 */
extern char D_00200AC0[];
extern void func_02B9C8(void *, void *, int, int, int, int);

void func_02F678(void)
{
    int v[2];

    v[0] = 2;
    v[1] = 1;
    func_02B9C8(D_00200AC0, D_00200AC0 + 0x2c, 0x200, v[0], 4, 9);
}
