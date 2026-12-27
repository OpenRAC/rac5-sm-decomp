/* RAC5 role
 * Symbol: func_11CC50
 * Name: ResetMatchResults
 * Kind: descriptive
 * Subsystem: Multiplayer
 * Confidence: high
 * Behavior: Clears the results timeout, player statistics and summary, then delays both
 *   players' input for 16 frames.
 * Evidence: The two clears cover four 192-byte records in D_002E1290 and the 128-byte
 *   summary D_002E1210 drawn by the results tables.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x11DE88
 */
extern int D_001B9690;
extern unsigned char D_002E1290[];
extern unsigned char D_002E1210[];

int func_0A4928(int a);
int func_0B9100(int a);
void func_0B8CB8(int a);
void *memset(void *s, int c, unsigned int n);

void func_11CC50(void)
{
    int i;

    func_0A4928(6);
    D_001B9690 = 0;
    memset(D_002E1290, 0, 0x300);
    memset(D_002E1210, 0, 0x80);
    i = 0;
    do {
        func_0B9100(i);
        i++;
        func_0B8CB8(16);
    } while (i < 2);
}
