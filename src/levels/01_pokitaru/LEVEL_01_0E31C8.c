/* LEVEL_01:0x0E31C8. Sets the key kind and submits a four-word effect record. */
extern unsigned char D_000E0998[], D_000E0788[];
extern void func_096948(unsigned int *, unsigned int, unsigned int, int, int, int, unsigned int);
extern int func_096B20(const void *);

int func_0E31C8(unsigned int key)
{
    unsigned int record[4];

    key = (key & ~0x3cU) | 4U;
    key = (key & ~3U) | 1U;
    func_096948(record, key, (unsigned int)D_000E0998, 0x54, 0, -1, (unsigned int)D_000E0788);
    return func_096B20(record);
}
