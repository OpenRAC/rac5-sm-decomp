/* RAC5 role
 * Symbol: func_11C2E0
 * Name: ResetMatchResults
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: high
 * Behavior: Clears the results timeout, player statistics and summary, then delays both
 *   players' input for 16 frames.
 * Evidence: The two clears cover four 192-byte records in D_002E1110 and the 128-byte
 *   summary D_002E1090 drawn by the results tables.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x11D518
 */
extern int D_001B8518;
extern unsigned char D_002E1110[];
extern unsigned char D_002E1090[];

int func_0A50B0(int a);
int func_0B9828(int a);
void func_0B93E0(int a);
void *memset(void *s, int c, unsigned int n);

void func_11C2E0(void)
{
    int i;

    func_0A50B0(6);
    D_001B8518 = 0;
    memset(D_002E1110, 0, 0x300);
    memset(D_002E1090, 0, 0x80);
    i = 0;
    do {
        func_0B9828(i);
        i++;
        func_0B93E0(16);
    } while (i < 2);
}
