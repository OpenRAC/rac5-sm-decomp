/* LEVEL_08:0x09B9D0 -- placement copy of LEVEL_01_093AB0.c: packs a level, flags and a 16-bit id into one command word, submits it, and returns a cleared 0x70-byte record obtained for the resulting handle (0 when there is none). */
struct PAR_Group;

extern void func_09E868(unsigned int *, unsigned int, unsigned int, int, int, int, unsigned int);
extern int func_09EB80(void *);
extern void *func_09F7D8(int handle);
extern void *func_09F6B0(int *out, int handle, int one);
extern void func_09B048(void);
extern void func_099848(struct PAR_Group *);
extern void *memset(void *, int, unsigned int);

void *func_09B9D0(int a, int b, unsigned int c, int kind)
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
    func_09E868(buf, word, (unsigned int)func_09B048, 0x70, 1, -1, (unsigned int)func_099848);
    handle = func_09EB80(buf);
    if (handle == -1) {
        return 0;
    }
    if (kind == 1) {
        rec = func_09F7D8(handle);
        if (rec == 0) {
            return 0;
        }
    } else {
        rec = func_09F6B0(&ok, handle, 1);
        if (ok == 0) {
            return 0;
        }
    }
    memset(rec, 0, 0x70);
    return rec;
}
