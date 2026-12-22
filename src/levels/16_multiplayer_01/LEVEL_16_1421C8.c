/* RAC5 role
 * Symbol: func_1421C8
 * Name: CountEnemiesAroundShot
 * Kind: descriptive
 * Subsystem: Weapons / Crossbow
 * Confidence: medium
 * Behavior: Counts the objects near a shot that can set it off. Collects up
 *   to 32 objects within the given radius of its position with func_01AA58 and
 *   leaves out characters that func_0383B8 does not report as opponents of the
 *   shot. Returns the count.
 * Evidence: The class key 0xC7358C6B selects the characters. The update
 *   function of the crossbow shot ends its waiting time when the count is not
 *   zero.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x1421C8; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x1421C8 */
extern int func_01AA58(unsigned int *buf, int n, unsigned char *p, int a3, int t4, int t5, int t6, float radius);
extern int func_0383B8(const void *actor, const void *other);

int func_1421C8(unsigned char *o, float radius)
{
    unsigned int i;
    unsigned int buf[0x20];
    unsigned int n;

    n = func_01AA58(buf, 0x20, o + 0x30, 0x129, 0x101, 2, 1, radius);
    for (i = 0; i < n; i++) {
        unsigned char *e = (unsigned char *)buf[i];
        if (*(unsigned int *)(*(unsigned char **)(e + 0x40) + 0x24) == 0xC7358C6Bu) {
            if (func_0383B8((const void *)(**(unsigned int **)(e + 0x58)), o) == 0) {
                n = n - 1;
            }
        }
    }
    return n;
}
