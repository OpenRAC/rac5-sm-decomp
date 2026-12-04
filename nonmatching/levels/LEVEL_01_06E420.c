/* USA LEVEL_01.REL:0x06E420, 92 bytes. The pinned link reproduces this
 * placement. The other placements first differ at +0x1C or +0x2C.
 * Reopen with a verified code-address binding for the adjacent callback
 * and placement-local bindings for the two accepted cache helpers.
 */
extern void func_096948(unsigned int *record, unsigned int first,
                        unsigned int second, int third, int fourth,
                        int fifth, unsigned int sixth);
extern int func_096B20(const void *key_data);

/* The key stores the callback's address as a word. */
extern unsigned char D_0006E480[];

int func_06E420(unsigned int flags)
{
    unsigned int key[4];

    flags = (flags & ~3u) | 1u;
    flags = (flags & ~0x3Cu) | 0x18u;
    func_096948(key, flags, (unsigned int)D_0006E480, 0x28, 0, -1, 0);
    return func_096B20(key);
}
