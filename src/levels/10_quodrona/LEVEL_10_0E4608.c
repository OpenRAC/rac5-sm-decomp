/* USA LEVEL_10.REL copy of the accepted LEVEL_01.REL source src/levels/01_pokitaru/LEVEL_01_0E31C8.c
   (LEVEL_01.REL 0x0E31C8), placed at 0x0E4608..+96. Calls and data
   use this module's local addresses; the comments below describe the original. */
/* LEVEL_01:0x0E31C8. Sets the key kind and submits a four-word effect record. */
extern unsigned char D_000E1DD8[], D_000E1BC8[];
extern void func_096CB8(unsigned int *, unsigned int, unsigned int, int, int, int, unsigned int);
extern int func_096E90(const void *);

int func_0E31C8(unsigned int key)
{
    unsigned int record[4];

    key = (key & ~0x3cU) | 4U;
    key = (key & ~3U) | 1U;
    func_096CB8(record, key, (unsigned int)D_000E1DD8, 0x54, 0, -1, (unsigned int)D_000E1BC8);
    return func_096E90(record);
}
