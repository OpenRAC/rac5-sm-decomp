/* RAC5 role
 * Symbol: func_11BC58
 * Name: ResetMatchResults
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: high
 * Behavior: Clears the results timeout, player statistics and summary, then delays both
 *   players' input for 16 frames.
 * Evidence: The two clears cover four 192-byte records in D_002D2410 and the 128-byte
 *   summary D_002D2390 drawn by the results tables.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x11CE90
 */
extern int D_001ABB10;
extern unsigned char D_002D2410[];
extern unsigned char D_002D2390[];

int func_0A4590(int a);
int func_0B8D68(int a);
void func_0B8920(int a);
void *memset(void *s, int c, unsigned int n);

void func_11BC58(void)
{
    int i;

    func_0A4590(6);
    D_001ABB10 = 0;
    memset(D_002D2410, 0, 0x300);
    memset(D_002D2390, 0, 0x80);
    i = 0;
    do {
        func_0B8D68(i);
        i++;
        func_0B8920(16);
    } while (i < 2);
}
