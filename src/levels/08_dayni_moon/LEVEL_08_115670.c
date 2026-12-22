/* RAC5 role
 * Symbol: func_115670
 * Name: FindParticleGroup
 * Kind: inferred
 * Subsystem: Particles / Registration
 * Confidence: medium
 * Behavior: Builds a particle group key from a packed word and the handler
 *   D_00115188 and returns the index of its cached record. The low six bits of
 *   the word are replaced by the value 4.
 * Evidence: func_09E868 fills the four-word key from the packed word, the
 *   handler and the size 16, and func_09EA40 finds the key among the cached
 *   records, or creates a record, and returns its index. The caller starts a
 *   particle group with the result.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x115670; one complete USA placement
 */

/* LEVEL_08.REL:0x115670 */
extern void func_09E868(unsigned int *record, unsigned int first, unsigned int second, int third, int fourth, int fifth, unsigned int sixth);
extern int func_09EA40(unsigned int *a0);
extern char D_00115188[];

int func_115670(unsigned int a0)
{
    unsigned int buf[4];
    unsigned int flags;

    flags = (a0 & ~0x3Cu) | 4;
    func_09E868(buf, flags & ~3u, (unsigned int)D_00115188, 16, 0, -1, 0);
    return func_09EA40(buf);
}
