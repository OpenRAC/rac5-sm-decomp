/* USA boot SCUS_976.15, func_01E9B150.
 * Activates the query and applies its value to matching loaded references.
 * ProDG 2.95.3 and Ps2EeAs reproduce the 276-byte body in an isolated link.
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
extern int strcmp(const char *left, const char *right);
extern int func_01E9B010(const struct DllFixup *entries, unsigned int count,
                         unsigned int selector, unsigned int base);

int func_01E9B150(DllSymbol *query)
{
    DllImage *object;
    const char *name;
    unsigned int key;
    unsigned int value;

    query->active = 1;
    key = query->key;
    value = query->value;
    name = query->name;
    for (object = D_01EFAEA4; object != 0; object = object->next) {
        unsigned int remaining = object->symbol_count;
        DllSymbol *symbol = object->symbols;
        if (remaining != 0) {
            do {
                if (symbol->key == key && strcmp(symbol->name, name) == 0 &&
                    (symbol->kind == 1 || symbol->kind == 3)) {
                    if (func_01E9B010(object->fixups, object->fixup_count,
                                      symbol - object->symbols, value) == 0)
                        return 0;
                    break;
                }
                symbol++;
            } while (--remaining != 0);
        }
    }
    return 1;
}
