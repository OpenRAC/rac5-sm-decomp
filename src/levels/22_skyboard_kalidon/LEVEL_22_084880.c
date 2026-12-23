/* RAC5 role
 * Symbol: func_084880
 * Name: CreatePriorityParticle
 * Kind: descriptive
 * Subsystem: Particles / Allocation
 * Confidence: medium
 * Behavior: Allocates one particle in a group that is chosen by a priority
 *   from 0 to 4, a texture number and a blend number, and clears its 0x70
 *   bytes. Returns the particle, or 0 when no group or no free particle is
 *   available. With a kind of 1 it takes the particle from another allocator.
 *   The last argument is not read.
 * Evidence: The values are packed into the first word of the group key,
 *   func_087718 fills the key, func_0879B8 finds or creates the group and
 *   func_088318 and func_0883F8 return a free particle. func_0826F8 and
 *   func_083EF8 are stored in the key as functions of the group. The caller
 *   that creates beams passes a flag as the last argument.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x084880; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x084880 */
struct PAR_Group;

extern void func_087718(unsigned int *, unsigned int, unsigned int, int, int, int, unsigned int);
extern int func_0879B8(void *);
extern void *func_0883F8(int handle);
extern void *func_088318(int *out, int handle, int one);
extern int func_083EF8(void *vertices, int capacity, void *list, void *context);
extern void func_0826F8(struct PAR_Group *);
extern void *memset(void *, int, unsigned int);

void *func_084880(int a, int b, unsigned int c, int kind, int unused)
{
    unsigned int buf[4];
    int level;
    int flag;
    int handle;
    int ok;
    void *rec;
    unsigned int word;
    unsigned int bits;

    flag = (b == 0);
    c &= 0xFFFF;
    if (a == 4) {
        a = 9;
    } else {
        level = 3;
        if (a < 3) {
            level = a;
        }
        if (level < 0) {
            level = 0;
        }
        a = 0x13 - level;
    }
    word = ((unsigned int)a << 27) | (c << 16);
    word |= (unsigned int)flag << 15;
    bits = ((unsigned int)b << 6) | 0x6000;
    word |= bits;
    word |= 0x21;
    func_087718(buf, word, (unsigned int)func_083EF8, 0x70, 1, -1, (unsigned int)func_0826F8);
    handle = func_0879B8(buf);
    if (handle == -1) {
        return 0;
    }
    if (kind == 1) {
        rec = func_0883F8(handle);
        if (rec == 0) {
            return 0;
        }
    } else {
        rec = func_088318(&ok, handle, 1);
        if (ok == 0) {
            return 0;
        }
    }
    memset(rec, 0, 0x70);
    return rec;
}
