/* USA boot SCUS_976.15, func_01E9B340.
 * Keeps the active definition or applies the supplied fallback symbol.
 * ProDG 2.95.3 and Ps2EeAs reproduce the 168-byte body in an isolated link.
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

int func_01E9B340(DllSymbol *entry)
{
    DllImage *module;
    for (module = D_01EFAEA4; module != 0; module = module->next) {
        unsigned int count = module->symbol_count;
        DllSymbol *symbol = module->symbols;
        while (count != 0) {
            if (symbol->active && symbol->key == entry->key &&
                strcmp(symbol->name, entry->name) == 0)
                return 1;
            ++symbol;
            --count;
        }
    }
    return func_01E9B150(entry);
}
