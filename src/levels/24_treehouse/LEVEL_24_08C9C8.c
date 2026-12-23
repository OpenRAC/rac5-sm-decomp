/* RAC5 role
 * Symbol: func_08C9C8
 * Name: CreateEffectParticle
 * Kind: descriptive
 * Subsystem: Particles / Creation
 * Confidence: high
 * Behavior: Creates one particle and returns its cleared 0x70-byte record,
 *   or null. The group key is packed from the layer, the blend mode, the
 *   texture number and fixed bits. With the value 1 in the fourth argument the
 *   record comes from the reserve function func_090690, otherwise from the
 *   emit function func_090580. The fifth argument is not read.
 * Evidence: func_08F748 fills the four-word group key, func_08FA60 finds or
 *   creates its record, and func_090580 is the body named PAR_Emit. The effect
 *   spawners write color, size, position and an update callback into the
 *   returned record. All callers pass 0 or 1 as the fifth argument.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x08C9C8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x08C9C8 */
struct PAR_Group;

extern void func_08F748(unsigned int *, unsigned int, unsigned int, int, int, int, unsigned int);
extern int func_08FA60(void *);
extern void *func_090690(int handle);
extern void *func_090580(int *out, int handle, int one);
extern void *memset(void *p, int c, unsigned int n);
extern int func_08B428(void *vertices, int capacity, void *list, void *context);
extern void func_08A728(struct PAR_Group *);

void *func_08C9C8(int a, int b, unsigned int c, int kind, int unused)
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
    func_08F748(buf, word, (unsigned int)func_08B428, 0x70, 1, -1, (unsigned int)func_08A728);
    handle = func_08FA60(buf);
    if (handle == -1) {
        return 0;
    }
    if (kind == 1) {
        rec = func_090690(handle);
        if (rec == 0) {
            return 0;
        }
    } else {
        rec = func_090580(&ok, handle, 1);
        if (ok == 0) {
            return 0;
        }
    }
    memset(rec, 0, 0x70);
    return rec;
}
