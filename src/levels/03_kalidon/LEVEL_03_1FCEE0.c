/* LEVEL_03:0x1FCEE0. Builds a four-word record and returns its cache index. */
extern unsigned char D_001FC6D8[];
extern void func_096578(unsigned int *, unsigned int, unsigned int, int, int, int, unsigned int);
extern int func_096750(const void *);

int func_1FCEE0(unsigned int key)
{
    unsigned int record[4];

    func_096578(record, key, (unsigned int)D_001FC6D8, 0x14, 0, 2, 0);
    return func_096750(record);
}
