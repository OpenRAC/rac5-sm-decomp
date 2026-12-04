/* USA boot SCUS_976.15, func_01E9B3E8.
 * Rebinds a removed symbol or clears the remaining matching fixup sites.
 * ProDG 2.95.3 and Ps2EeAs reproduce the 448-byte body in an isolated link.
 */
typedef struct DllSymbol {
    const char *name;
    unsigned int value;
    unsigned short key;
    unsigned char kind;
    unsigned char active;
} DllSymbol;

typedef struct DllImage {
    unsigned int signature;
    struct DllFixup *fixups;
    unsigned int fixup_count;
    DllSymbol *symbols;
    unsigned int symbol_count;
    unsigned char unknown_14[0x1c];
    struct DllImage *next;
} DllImage;

extern DllImage *D_01EFAEA4;
extern int strcmp(const char *, const char *);
extern int func_01E9B150(DllSymbol *);
extern int func_01E9B0C8(const struct DllFixup *entry, unsigned int count,
                         unsigned int index);

int func_01E9B3E8(const char *name, unsigned short key)
{
    DllImage *bank;
    DllSymbol *entry;
    DllSymbol *fallback = 0;
    unsigned int left;

    for (bank = D_01EFAEA4; bank != 0; bank = bank->next) {
        for (entry = bank->symbols, left = bank->symbol_count; left != 0; ++entry, --left) {
            if (entry->key == key && strcmp(entry->name, name) == 0) {
                switch (entry->kind) {
                case 2:
                case 4:
                    return func_01E9B150(entry);
                case 3:
                    if (fallback == 0)
                        fallback = entry;
                    break;
                }
            }
        }
    }
    if (fallback != 0)
        return func_01E9B150(fallback);

    for (bank = D_01EFAEA4; bank != 0; bank = bank->next) {
        for (entry = bank->symbols, left = bank->symbol_count; left != 0; ++entry, --left) {
            if (entry->key == key && strcmp(entry->name, name) == 0 &&
                (entry->kind == 1 || entry->kind == 3)) {
                if (func_01E9B0C8(bank->fixups, bank->fixup_count,
                                  entry - bank->symbols) == 0)
                    return 0;
                break;
            }
        }
    }
    return 1;
}
