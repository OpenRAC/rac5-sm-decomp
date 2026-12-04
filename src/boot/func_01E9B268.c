/* USA boot SCUS_976.15, func_01E9B268.
 * Keeps an active kind-2 or kind-4 definition and replaces other hits.
 * ProDG 2.95.3 and Ps2EeAs reproduce the 212-byte body in an isolated link.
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
extern int func_01E9B150(DllSymbol *input);
extern int strcmp(const char *left, const char *right);

int func_01E9B268(DllSymbol *input)
{
    DllImage *image;

    for (image = D_01EFAEA4; image != 0; image = image->next) {
        unsigned int remaining = image->symbol_count;
        DllSymbol *entry = image->symbols;

        for (; remaining != 0; --remaining, ++entry) {
            if (entry->active == 0)
                continue;
            if (entry->key != input->key)
                continue;
            if (strcmp(entry->name, input->name) != 0)
                continue;
            switch (entry->kind) {
            case 2:
            case 4:
                return 1;
            default:
                entry->active = 0;
                goto fallback;
            }
        }
    }
fallback:
    return func_01E9B150(input);
}
