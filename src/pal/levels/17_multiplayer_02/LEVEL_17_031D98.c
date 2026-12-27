/* RAC5 role
 * Symbol: func_031D98
 * Name: InitParticleContactQueue
 * Kind: descriptive
 * Subsystem: Particles / Update
 * Confidence: high
 * Behavior: Set up the shared particle contact queue with its storage immediately after
 *   the header.
 * Evidence: StartLevelSystems calls this initializer. func_02B800 builds the header with
 *   value 0x200 and UpdateParticleSystem passes D_001D4E08 to its motion step.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x031E88
 */
extern char D_001D4E08[];
extern void func_02B800(void *, void *, int, int, int, int);

void func_031D98(void)
{
    int v[2];

    v[0] = 2;
    v[1] = 1;
    func_02B800(D_001D4E08, D_001D4E08 + 0x2c, 0x200, v[0], 4, 9);
}
