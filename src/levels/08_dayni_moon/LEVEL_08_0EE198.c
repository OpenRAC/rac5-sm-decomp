/* USA LEVEL_08.REL copy of the accepted LEVEL_01.REL source src/levels/01_pokitaru/LEVEL_01_0E31C8.c
   (LEVEL_01.REL 0x0E31C8), placed at 0x0EE198..+96. Calls and data
   use this module's local addresses; the comments below describe the original. */
/* LEVEL_01:0x0E31C8. Sets the key kind and submits a four-word effect record. */
extern unsigned char D_000EB968[], D_000EB758[];
extern void func_09E868(unsigned int *, unsigned int, unsigned int, int, int, int, unsigned int);
extern int func_09EA40(const void *);

int func_0E31C8(unsigned int key)
{
    unsigned int record[4];

    key = (key & ~0x3cU) | 4U;
    key = (key & ~3U) | 1U;
    func_09E868(record, key, (unsigned int)D_000EB968, 0x54, 0, -1, (unsigned int)D_000EB758);
    return func_09EA40(record);
}
