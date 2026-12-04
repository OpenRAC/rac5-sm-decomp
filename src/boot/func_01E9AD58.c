/* USA boot SCUS_976.15, func_01E9AD58.
 * Returns the first active symbol value for the given name and key.
 * ProDG 2.95.3 and Ps2EeAs reproduce the 172-byte body in an isolated link.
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

unsigned int func_01E9AD58(const char *name, unsigned short key)
{
    DllImage *module;
    for (module = D_01EFAEA4; module != 0; module = module->next) {
        unsigned int count = module->symbol_count;
        DllSymbol *symbol = module->symbols;
        while (count != 0) {
            if (symbol->active && symbol->key == key &&
                strcmp(symbol->name, name) == 0)
                return symbol->value;
            ++symbol;
            --count;
        }
    }
    return 0;
}
