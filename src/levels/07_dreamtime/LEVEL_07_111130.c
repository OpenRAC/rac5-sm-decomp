/* RAC5 role
 * Symbol: func_111130
 * Name: FindParticleGroupByFields
 * Kind: descriptive
 * Subsystem: Particles / Groups
 * Confidence: high
 * Behavior: Packs six small fields into the first word of a particle group
 *   key, adds the constant bits 0x1005, fills the rest of the key and returns
 *   the number of the group with this key. The group is created when it does
 *   not exist yet.
 * Evidence: func_0987D0 writes the key into the local buffer with the name
 *   D_0010FFC8, and func_0989A8 searches the group table for the four words of
 *   the key and returns the index that this function hands on.
 *   LEVEL_01:0x19FEA0 stores the result as a group number. The meaning of the
 *   single fields is not established.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x111130; 8 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x111130 */
extern void func_0987D0(unsigned int *record, unsigned int first, unsigned int second, int third, int fourth, int fifth, unsigned int sixth);
extern int func_0989A8(void *a0);
extern char D_0010FFC8[];

int func_111130(unsigned int a0, unsigned int a1, unsigned int a2, unsigned int a3, unsigned int a4, unsigned int a5)
{
    unsigned int buf[4];
    unsigned int m;
    unsigned int t;

    m = (a1 << 27) | (a0 << 16);
    m = m | (a2 << 14);
    m = m | (a3 << 13);
    t = (a4 << 10) | 0x1000;
    m = m | t;
    m = m | (a5 << 6);
    m = m | 5;
    func_0987D0(buf, m, (unsigned int)D_0010FFC8, 0x44, 0, -1, 0);
    return func_0989A8(buf);
}
