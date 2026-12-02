/* LEVEL_16:0x084E20 -- placement copy of LEVEL_01_093BC8.c: builds a packed request word, looks up a slot and returns a cleared entry for it. */
struct PAR_Group;

extern void func_087530(unsigned int *, unsigned int, unsigned int, int, int, int, unsigned int);
extern int func_0877D0(void *);
extern void *func_0882A8(int handle);
extern void *func_0881C8(int *out, int handle, int one);
extern void *memset(void *p, int c, unsigned int n);
extern void func_083880(void);
extern void func_082B80(struct PAR_Group *);

void *func_084E20(int a, int b, unsigned int c, int kind)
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
    func_087530(buf, word, (unsigned int)func_083880, 0x70, 1, -1, (unsigned int)func_082B80);
    handle = func_0877D0(buf);
    if (handle == -1) {
        return 0;
    }
    if (kind == 1) {
        rec = func_0882A8(handle);
        if (rec == 0) {
            return 0;
        }
    } else {
        rec = func_0881C8(&ok, handle, 1);
        if (ok == 0) {
            return 0;
        }
    }
    memset(rec, 0, 0x70);
    return rec;
}
