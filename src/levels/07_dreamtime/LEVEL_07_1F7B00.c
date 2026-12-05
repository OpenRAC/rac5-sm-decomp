/* LEVEL_07:0x1F7B00. Builds a four-word record and returns its cache index. */
extern unsigned char D_001F72F8[];
extern void func_0987D0(unsigned int *, unsigned int, unsigned int, int, int, int, unsigned int);
extern int func_0989A8(const void *);

int func_1F7B00(unsigned int key)
{
    unsigned int record[4];

    func_0987D0(record, key, (unsigned int)D_001F72F8, 0x14, 0, 2, 0);
    return func_0989A8(record);
}
