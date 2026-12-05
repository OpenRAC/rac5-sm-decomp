/* LEVEL_08:0x2296F8. Builds a four-word record and returns its cache index. */
extern unsigned char D_00228EF0[];
extern void func_09E868(unsigned int *, unsigned int, unsigned int, int, int, int, unsigned int);
extern int func_09EA40(const void *);

int func_2296F8(unsigned int key)
{
    unsigned int record[4];

    func_09E868(record, key, (unsigned int)D_00228EF0, 0x14, 0, 2, 0);
    return func_09EA40(record);
}
