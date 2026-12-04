/* USA boot SCUS_976.15, func_01E9B0C8.
 * Clears the selected fixup sites using their relocation kinds.
 * ProDG 2.95.3 and Ps2EeAs reproduce the 132-byte body in an isolated link.
 */
typedef struct DllFixup {
    void *site;
    unsigned int info;
    int addend;
} DllFixup;

extern int func_01E9B0A8(void *site, unsigned int kind);

int func_01E9B0C8(const DllFixup *entry, unsigned int count, unsigned int index)
{
    while (count-- != 0) {
        unsigned int selector = entry->info;

        if ((selector >> 8) == index &&
            func_01E9B0A8(entry->site, selector & 0xff) == 0)
            return 0;
        ++entry;
    }
    return 1;
}
