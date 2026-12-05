/* LEVEL_24:0x1B5528. Builds a four-word record and returns its cache index. */
extern unsigned char D_001B4D20[];
extern void func_08F748(unsigned int *, unsigned int, unsigned int, int, int, int, unsigned int);
extern int func_08F920(const void *);

int func_1B5528(unsigned int key)
{
    unsigned int record[4];

    func_08F748(record, key, (unsigned int)D_001B4D20, 0x14, 0, 2, 0);
    return func_08F920(record);
}
