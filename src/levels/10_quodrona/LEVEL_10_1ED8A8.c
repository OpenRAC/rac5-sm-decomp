/* LEVEL_10:0x1ED8A8. Builds a four-word record and returns its cache index. */
extern unsigned char D_001ED0A0[];
extern void func_096CB8(unsigned int *, unsigned int, unsigned int, int, int, int, unsigned int);
extern int func_096E90(const void *);

int func_1ED8A8(unsigned int key)
{
    unsigned int record[4];

    func_096CB8(record, key, (unsigned int)D_001ED0A0, 0x14, 0, 2, 0);
    return func_096E90(record);
}
