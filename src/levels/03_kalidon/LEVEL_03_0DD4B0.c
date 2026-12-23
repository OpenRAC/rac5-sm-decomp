/* RAC5 role
 * Symbol: func_0DD4B0
 * Name: InitOrbitTrailGroup
 * Kind: descriptive
 * Subsystem: Particles / Orbit trail
 * Confidence: medium
 * Behavior: Creates the particle group for sprites that orbit an object,
 *   when it does not exist yet. The draw priority from 0 to 4, the texture
 *   number, the blend bits and a flag that shifts the priority are packed into
 *   the key of the group.
 * Evidence: func_096578 fills the description of a group with the key, a
 *   record size of 64 bytes, the draw callback func_0DEC00 and the update
 *   callback func_0DF768, and func_096750 finds or creates the group.
 *   func_0DF768 moves the sprites around their object. LEVEL_01:0x1DB8C8 calls
 *   this function while it loads the effects of a level.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x0DD4B0; 10 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x0DD4B0 */
extern unsigned int D_002B2C40[];
extern int func_0DEC00(void *vertices, int capacity, void *list, void *context);
extern void func_0DF768(void *particle);
extern void func_096578(unsigned int *record, unsigned int first, unsigned int second, int third, int fourth, int fifth, unsigned int sixth);
extern int func_096750(void *buf);

void func_0DD4B0(int kind, int idx, int x, int flag)
{
    unsigned int buf[4];
    int c;
    int field;
    unsigned int low;
    unsigned int word;

    flag = flag != 0;
    if (kind == 4) {
        field = 9;
    } else {
        c = 3;
        if (kind < 3)
            c = kind;
        if (c < 0)
            c = 0;
        field = (((flag ^ 1) != 0) ? 23 : 19) - c;
    }
    word = ((unsigned int)field << 27) | (D_002B2C40[idx] << 16);
    low = (x << 6) | 0x7000;
    func_096578(buf, (word | low) | 5, (unsigned int)func_0DEC00, 0x40, 0, -1, (unsigned int)func_0DF768);
    func_096750(buf);
}
