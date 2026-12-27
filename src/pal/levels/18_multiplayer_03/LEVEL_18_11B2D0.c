/* RAC5 role
 * Symbol: func_11B2D0
 * Name: ResetMatchResults
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: high
 * Behavior: Clears the results timeout, player statistics and summary, then delays both
 *   players' input for 16 frames.
 * Evidence: The two clears cover four 192-byte records in D_002E1490 and the 128-byte
 *   summary D_002E1410 drawn by the results tables.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x11C508
 */
extern int D_001B9998;
extern unsigned char D_002E1490[];
extern unsigned char D_002E1410[];

int func_0A40A8(int a);
int func_0B8800(int a);
void func_0B83B8(int a);
void *memset(void *s, int c, unsigned int n);

void func_11B2D0(void)
{
    int i;

    func_0A40A8(6);
    D_001B9998 = 0;
    memset(D_002E1490, 0, 0x300);
    memset(D_002E1410, 0, 0x80);
    i = 0;
    do {
        func_0B8800(i);
        i++;
        func_0B83B8(16);
    } while (i < 2);
}
