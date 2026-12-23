/* RAC5 role
 * Symbol: func_096CC0
 * Name: CreateEffectParticle
 * Kind: descriptive
 * Subsystem: Particles / Creation
 * Confidence: high
 * Behavior: Creates one particle and returns its cleared 0x70-byte record,
 *   or null. The group key is packed from the layer, the blend mode, the
 *   texture number and fixed bits. With the value 1 in the fourth argument the
 *   record comes from the reserve function func_09A840, otherwise from the
 *   emit function func_09A760. The fifth argument is not read.
 * Evidence: func_099A40 fills the four-word group key, func_099D58 finds or
 *   creates its record, and func_09A760 is the body named PAR_Emit. The effect
 *   spawners write color, size, position and an update callback into the
 *   returned record. All callers pass 0 or 1 as the fifth argument.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x096CC0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x096CC0 */
struct PAR_Group;

extern void func_099A40(unsigned int *, unsigned int, unsigned int, int, int, int, unsigned int);
extern int func_099D58(void *);
extern void *func_09A840(int handle);
extern void *func_09A760(int *out, int handle, int one);
extern void *memset(void *p, int c, unsigned int n);
extern int func_095720(void *vertices, int capacity, void *list, void *context);
extern void func_094A20(struct PAR_Group *);

void *func_096CC0(int a, int b, unsigned int c, int kind, int unused)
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
    bits = ((unsigned int)b << 6) | 0x7000;
    word |= bits;
    word |= 0x19;
    func_099A40(buf, word, (unsigned int)func_095720, 0x70, 1, -1, (unsigned int)func_094A20);
    handle = func_099D58(buf);
    if (handle == -1) {
        return 0;
    }
    if (kind == 1) {
        rec = func_09A840(handle);
        if (rec == 0) {
            return 0;
        }
    } else {
        rec = func_09A760(&ok, handle, 1);
        if (ok == 0) {
            return 0;
        }
    }
    memset(rec, 0, 0x70);
    return rec;
}
