/* LEVEL_06:0x1D3798. Builds a four-word record and returns its cache index. */
extern unsigned char D_001D2F90[];
extern void func_08F598(unsigned int *, unsigned int, unsigned int, int, int, int, unsigned int);
extern int func_08F770(const void *);

int func_1D3798(unsigned int key)
{
    unsigned int record[4];

    func_08F598(record, key, (unsigned int)D_001D2F90, 0x14, 0, 2, 0);
    return func_08F770(record);
}
