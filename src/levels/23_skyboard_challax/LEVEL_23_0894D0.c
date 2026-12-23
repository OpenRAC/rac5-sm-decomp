/* RAC5 role
 * Symbol: func_0894D0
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
 *   func_08C368 fills the key, func_08C680 finds or creates the group and
 *   func_08CFE0 and func_08D0C0 return a free particle. func_087348 and
 *   func_088B48 are stored in the key as functions of the group. The caller
 *   that creates beams passes a flag as the last argument.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x0894D0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x0894D0 */
struct PAR_Group;

extern void func_08C368(unsigned int *, unsigned int, unsigned int, int, int, int, unsigned int);
extern int func_08C680(void *);
extern void *func_08D0C0(int handle);
extern void *func_08CFE0(int *out, int handle, int one);
extern int func_088B48(void *vertices, int capacity, void *list, void *context);
extern void func_087348(struct PAR_Group *);
extern void *memset(void *, int, unsigned int);

void *func_0894D0(int a, int b, unsigned int c, int kind, int unused)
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
    func_08C368(buf, word, (unsigned int)func_088B48, 0x70, 1, -1, (unsigned int)func_087348);
    handle = func_08C680(buf);
    if (handle == -1) {
        return 0;
    }
    if (kind == 1) {
        rec = func_08D0C0(handle);
        if (rec == 0) {
            return 0;
        }
    } else {
        rec = func_08CFE0(&ok, handle, 1);
        if (ok == 0) {
            return 0;
        }
    }
    memset(rec, 0, 0x70);
    return rec;
}
