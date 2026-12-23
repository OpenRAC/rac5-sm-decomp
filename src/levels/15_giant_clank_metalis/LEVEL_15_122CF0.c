/* RAC5 role
 * Symbol: func_122CF0
 * Name: InitDebrisGroup
 * Kind: descriptive
 * Subsystem: Giant Clank / Falling debris
 * Confidence: high
 * Behavior: Creates the particle group of the falling debris and returns its
 *   number. It first stores the number of a second group for the sparks. The
 *   six arguments are packed into the key: the priority, the texture and the
 *   render bits.
 * Evidence: func_121CF0 returns the number of the group with a fixed key.
 *   func_07A808 fills the description of a group with the key, a record size
 *   of 40 bytes, the draw callback func_122680 and the update callback
 *   func_121D40, and func_07A9E0 finds or creates the group. LEVEL_15:0x0F4F78
 *   calls this function while it creates the groups of the module.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x122CF0, LEVEL_21.REL + 0x122CF0; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x122CF0 */
extern int func_121CF0(unsigned int key);
extern void func_07A808(unsigned int *record, unsigned int first, unsigned int second, int third, int fourth, int fifth, unsigned int sixth);
extern int func_07A9E0(const void *buf);
extern int D_002F2D08;
extern int func_122680(void *vertices, int capacity, void *list, void *context);
extern void func_121D40(void *particle);

int func_122CF0(unsigned int a, unsigned int b, unsigned int c, unsigned int d, unsigned int e, unsigned int f)
{
    unsigned int buf[4];
    unsigned int m;
    unsigned int t;

    D_002F2D08 = func_121CF0(0xA7FC1041);
    m = (a << 27) | (b << 16);
    m = m | (c << 15);
    m = m | (d << 14);
    t = (e << 10) | 0x3000;
    m = m | t;
    m = m | (f << 6);
    func_07A808(buf, m | 4, (unsigned int)func_122680, 0x28, 0, -1, (unsigned int)func_121D40);
    return func_07A9E0(buf);
}
