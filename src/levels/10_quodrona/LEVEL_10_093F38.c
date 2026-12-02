/* LEVEL_10:0x093F38 -- placement copy of LEVEL_01_093BC8.c: builds a packed request word, looks up a slot and returns a cleared entry for it. */
struct PAR_Group;

extern void func_096CB8(unsigned int *, unsigned int, unsigned int, int, int, int, unsigned int);
extern int func_096FD0(void *);
extern void *func_097C00(int handle);
extern void *func_097AF0(int *out, int handle, int one);
extern void *memset(void *p, int c, unsigned int n);
extern void func_092998(void);
extern void func_091C98(struct PAR_Group *);

void *func_093F38(int a, int b, unsigned int c, int kind)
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
    func_096CB8(buf, word, (unsigned int)func_092998, 0x70, 1, -1, (unsigned int)func_091C98);
    handle = func_096FD0(buf);
    if (handle == -1) {
        return 0;
    }
    if (kind == 1) {
        rec = func_097C00(handle);
        if (rec == 0) {
            return 0;
        }
    } else {
        rec = func_097AF0(&ok, handle, 1);
        if (ok == 0) {
            return 0;
        }
    }
    memset(rec, 0, 0x70);
    return rec;
}
