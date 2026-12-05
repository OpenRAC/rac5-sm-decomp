/* LEVEL_15:0x13D850. Builds a four-word record and returns its cache index. */
extern unsigned char D_0013D148[];
extern void func_07A808(unsigned int *, unsigned int, unsigned int, int, int, int, unsigned int);
extern int func_07A9E0(const void *);

int func_13D850(unsigned int key)
{
    unsigned int record[4];

    func_07A808(record, key, (unsigned int)D_0013D148, 0x14, 0, 2, 0);
    return func_07A9E0(record);
}
