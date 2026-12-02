/* USA boot SCUS_976.15, func_01E9B010.
 * Applies the named fixups for one symbol index, stopping on failure.
 * ProDG 2.95.3 and Ps2EeAs reproduce the 152-byte body in an isolated link.
 */
typedef struct DllFixup {
    void *site;
    unsigned int info;
    int addend;
} DllFixup;

extern int func_01E9AE08(void *, unsigned int, unsigned int);

int func_01E9B010(const DllFixup *entries, unsigned int count,
                  unsigned int selector, unsigned int base)
{
    while (count--) {
        unsigned int info = entries->info;
        if ((info >> 8) == selector &&
            func_01E9AE08(entries->site, info & 0xff,
                          base + entries->addend) == 0)
            return 0;
        ++entries;
    }
    return 1;
}
