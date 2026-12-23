/* RAC5 role
 * Symbol: func_084650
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
 *   func_086E78 fills the key, func_087118 finds or creates the group and
 *   func_087B10 and func_087BF0 return a free particle. func_0824C8 and
 *   func_083CC8 are stored in the key as functions of the group. The caller
 *   that creates beams passes a flag as the last argument.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x084650; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x084650 */
struct PAR_Group;

extern void func_086E78(unsigned int *, unsigned int, unsigned int, int, int, int, unsigned int);
extern int func_087118(void *);
extern void *func_087BF0(int handle);
extern void *func_087B10(int *out, int handle, int one);
extern int func_083CC8(void *vertices, int capacity, void *list, void *context);
extern void func_0824C8(struct PAR_Group *);
extern void *memset(void *, int, unsigned int);

void *func_084650(int a, int b, unsigned int c, int kind, int unused)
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
    func_086E78(buf, word, (unsigned int)func_083CC8, 0x70, 1, -1, (unsigned int)func_0824C8);
    handle = func_087118(buf);
    if (handle == -1) {
        return 0;
    }
    if (kind == 1) {
        rec = func_087BF0(handle);
        if (rec == 0) {
            return 0;
        }
    } else {
        rec = func_087B10(&ok, handle, 1);
        if (ok == 0) {
            return 0;
        }
    }
    memset(rec, 0, 0x70);
    return rec;
}
