/* LEVEL_09:0x1CE6B8. Builds a four-word record and returns its cache index. */
extern unsigned char D_001CDEB0[];
extern void func_0930A0(unsigned int *, unsigned int, unsigned int, int, int, int, unsigned int);
extern int func_093278(const void *);

int func_1CE6B8(unsigned int key)
{
    unsigned int record[4];

    func_0930A0(record, key, (unsigned int)D_001CDEB0, 0x14, 0, 2, 0);
    return func_093278(record);
}
