/* LEVEL_01:0x1D44B0. Sets the key kind and submits a four-word effect record. */
extern unsigned char D_001D5088[], D_001D4E98[];
extern void func_096948(unsigned int *, unsigned int, unsigned int, int, int, int, unsigned int);
extern int func_096B20(const void *);

int func_1D44B0(unsigned int key)
{
    unsigned int record[4];

    key = (key & ~0x3cU) | 4U;
    key = (key & ~3U) | 1U;
    func_096948(record, key, (unsigned int)D_001D5088, 0x3c, 0, -1, (unsigned int)D_001D4E98);
    return func_096B20(record);
}
