/* USA LEVEL_02.REL copy of the accepted LEVEL_01.REL source src/levels/01_pokitaru/LEVEL_01_0E31C8.c
   (LEVEL_01.REL 0x0E31C8), placed at 0x0E9B58..+96. Calls and data
   use this module's local addresses; the comments below describe the original. */
/* LEVEL_01:0x0E31C8. Sets the key kind and submits a four-word effect record. */
extern unsigned char D_000E7328[], D_000E7118[];
extern void func_09D018(unsigned int *, unsigned int, unsigned int, int, int, int, unsigned int);
extern int func_09D1F0(const void *);

int func_0E31C8(unsigned int key)
{
    unsigned int record[4];

    key = (key & ~0x3cU) | 4U;
    key = (key & ~3U) | 1U;
    func_09D018(record, key, (unsigned int)D_000E7328, 0x54, 0, -1, (unsigned int)D_000E7118);
    return func_09D1F0(record);
}
