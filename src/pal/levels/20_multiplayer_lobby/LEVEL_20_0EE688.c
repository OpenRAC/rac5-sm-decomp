/* RAC5 role
 * Symbol: func_0EE688
 * Name: ResetMatchResults
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: high
 * Behavior: Clears the results timeout, player statistics and summary, then delays both
 *   players' input for 16 frames.
 * Evidence: The two clears cover four 192-byte records in D_00204668 and the 128-byte
 *   summary D_002045E8 drawn by the results tables.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x0EF860
 */
extern int D_0011ABB8;
extern unsigned char D_00204668[];
extern unsigned char D_002045E8[];

int func_08F6B0(int a);
int func_0A3D58(int a);
void func_0A3910(int a);
void *memset(void *s, int c, unsigned int n);

void func_0EE688(void)
{
    int i;

    func_08F6B0(6);
    D_0011ABB8 = 0;
    memset(D_00204668, 0, 0x300);
    memset(D_002045E8, 0, 0x80);
    i = 0;
    do {
        func_0A3D58(i);
        i++;
        func_0A3910(16);
    } while (i < 2);
}
