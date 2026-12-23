/* RAC5 role
 * Symbol: func_01E9B5A8
 * Name: RelocateModule
 * Kind: descriptive
 * Subsystem: Module loader / Relocation
 * Confidence: high
 * Behavior: Prepares a loaded module for use at its base address. It adds
 *   the base to the addresses in the header and in the symbol table, binds
 *   imported symbols and publishes exported ones, applies a packed list of
 *   address corrections, then the named corrections and a list of pointers,
 *   and appends the module to the list of loaded modules. Returns 0, or an
 *   error number: 7 for an unknown symbol kind, 8 and 9 for a symbol that
 *   cannot be published, 10 for a correction that fails.
 * Evidence: snDllLoaded calls it after the signature check of func_01E9AD00.
 *   func_01E9AE08 applies one correction, func_01E9AD58 finds a symbol by
 *   name, func_01E9B268 and func_01E9B340 publish one, and D_01EFAEA4 is the
 *   module list that snDllUnload walks. The use of the header word 0x38 is
 *   unknown.
 * Scope: SCUS_976.15, BOOT 0x01E9B5A8, one placement
 */

/* USA boot 0x01E9B5A8, 1004 bytes. */
typedef struct DllSymbol {
    const char *name;
    unsigned int value;
    unsigned short key;
    unsigned char kind;
    unsigned char active;
} DllSymbol;

typedef struct DllFixup {
    void *site;
    unsigned int info;
    int addend;
} DllFixup;

typedef struct DllImage {
    unsigned int signature;
    unsigned int fixups;
    unsigned int fixup_count;
    unsigned int symbols;
    unsigned int symbol_count;
    unsigned int id;
    unsigned int loaded_callback;
    unsigned int unload_callback;
    unsigned int pointers;
    unsigned int pointer_count;
    unsigned int alignment;
    unsigned int unknown_2C;
    struct DllImage *next;
    unsigned int relocations;
    unsigned int unknown_38;
} DllImage;

extern DllImage *D_01EFAEA4;
extern unsigned int func_01E9AD58(const char *name, unsigned short key);
extern int func_01E9AE08(void *site, unsigned int type, unsigned int value);
extern int func_01E9B268(DllSymbol *symbol);
extern int func_01E9B340(DllSymbol *symbol);
extern void snDllCacheFlush(void);

/* Little-endian word at any address. */
#define READ_WORD(p) ((p)[0] | (p)[1] << 8 | (p)[2] << 16 | (p)[3] << 24)

int func_01E9B5A8(DllImage *module, unsigned int base)
{
    DllSymbol *symbol;
    DllFixup *fixup;
    DllImage *last;
    unsigned int *pointer;
    unsigned char *stream;
    unsigned int left;
    unsigned int site;

    if (module->fixups)
        module->fixups += base;
    if (module->symbols)
        module->symbols += base;
    if (module->id)
        module->id += base;
    if (module->loaded_callback)
        module->loaded_callback += base;
    if (module->unload_callback)
        module->unload_callback += base;
    if (module->pointers)
        module->pointers += base;
    if (module->relocations)
        module->relocations += base;
    if (module->unknown_38)
        module->unknown_38 += base;
    module->next = 0;

    symbol = (DllSymbol *)module->symbols;
    for (left = module->symbol_count; left != 0; left--) {
        symbol->name += base;
        symbol->active = 0;
        switch (symbol->kind) {
        default:
            return 7;
        case 0:
            symbol->value += base;
            break;
        case 2:
            symbol->value += base;
            if (func_01E9B268(symbol) == 0)
                return 8;
            break;
        case 1:
            symbol->value = func_01E9AD58(symbol->name, symbol->key);
            break;
        case 3:
            symbol->value += base;
            func_01E9B340(symbol);
            break;
        case 4:
            if (func_01E9B268(symbol) == 0)
                return 9;
            break;
        }
        symbol++;
    }

    if (module->relocations) {
        stream = (unsigned char *)module->relocations;
        site = 0;
        for (;;) {
            int type = *stream & 3;
            unsigned int step = *stream & ~3;

            stream++;
            if (step == 0) {
                unsigned int offset = READ_WORD(stream);

                stream += 4;
                if (offset == 0)
                    break;
                site = offset + base;
            } else {
                site += step;
            }
            switch (type) {
            case 0:
                func_01E9AE08((void *)site, 6, base + *(unsigned short *)site);
                break;
            case 1: {
                unsigned int value = *(unsigned short *)site << 16;
                unsigned char *next = stream;
                unsigned int low = site;
                int low_type;

                for (;;) {
                    unsigned int step;

                    low_type = *next & 3;
                    step = *next & ~3;
                    next++;
                    if (step == 0) {
                        unsigned int offset = READ_WORD(next);

                        next += 4;
                        if (offset == 0)
                            return 10;
                        low = offset + base;
                    } else {
                        low += step;
                    }
                    if (low_type == 0) {
                        value += *(short *)low;
                        break;
                    }
                }
                func_01E9AE08((void *)site, 5, base + value);
                break;
            }
            case 2:
                func_01E9AE08((void *)site, 4, base + ((*(unsigned int *)site & 0x3FFFFFF) << 2));
                break;
            case 3:
                func_01E9AE08((void *)site, 2, base + *(unsigned int *)site);
                break;
            }
        }
    }

    fixup = (DllFixup *)module->fixups;
    for (left = module->fixup_count; left != 0; left--) {
        fixup->site = (void *)(base + (unsigned int)fixup->site);
        if (func_01E9AE08(fixup->site, fixup->info & 0xFF,
                          ((DllSymbol *)module->symbols)[fixup->info >> 8].value + fixup->addend) == 0)
            return 10;
        fixup++;
    }

    pointer = (unsigned int *)module->pointers;
    for (left = module->pointer_count; left != 0; left--) {
        if (*pointer)
            *pointer += base;
        pointer++;
    }

    for (last = D_01EFAEA4; last->next; last = last->next)
        ;
    last->next = module;
    snDllCacheFlush();
    return 0;
}
