/* RAC5 role
 * Symbol: snDllUnload
 * Name: snDllUnload
 * Kind: recovered
 * Subsystem: Runtime / SN modules
 * Confidence: high
 * Behavior: Unlinks a loaded DLL from the module list, calls its unload
 *   callback, removes it from the registry, and rebinds or clears the users of
 *   each active symbol that it exported. It then flushes the caches and either
 *   notifies the debugger or prints the index of the unloaded module. Returns
 *   0, 5 when the module is not in the list, or 11 when it has no registry
 *   entry.
 * Evidence: The boot symbol and the message '###DLL:Unloaded %08x' name the
 *   operation. func_01E9BA80 clears the registry entry and returns its index,
 *   func_01E9B3E8 rebinds a removed symbol, and snDllCacheFlush flushes both
 *   caches.
 * Scope: SCUS_976.15, BOOT 0x01E9BCA0, one placement
 */

/* USA boot 0x01E9BCA0, 288 bytes. */
typedef struct DllSymbol {
    const char *name;
    unsigned int value;
    unsigned short key;
    unsigned char kind;
    unsigned char active;
} DllSymbol;

struct snDllModule {
    unsigned int signature;
    struct DllFixup *fixups;
    unsigned int fixup_count;
    DllSymbol *symbols;
    unsigned int symbol_count;
    int id;
    void (*loaded_callback)(void);
    void (*unload_callback)(void);
    char pad20[0x10];
    struct snDllModule *next;
};

extern struct snDllModule *D_01EFAEA4;
extern int notify;
extern int func_01E9BA80(struct snDllModule *module);
extern int func_01E9B3E8(const char *name, unsigned short key);
extern void snAllBreaksOut(void);
extern int snAllBreaksIn(void);
extern void snNotifyDebugger(void);
extern void snDllCacheFlush(void);
extern int printf(const char *format, ...);

int snDllUnload(struct snDllModule *module)
{
    struct snDllModule **link;
    DllSymbol *symbol;
    unsigned int left;
    int index;

    for (link = &D_01EFAEA4; *link != 0; link = &(*link)->next) {
        if (*link == module)
            break;
    }
    if (*link == 0)
        return 5;
    *link = (*link)->next;
    if (module->unload_callback)
        module->unload_callback();
    index = func_01E9BA80(module);
    if (index < 0)
        return 11;
    snAllBreaksOut();
    for (symbol = module->symbols, left = module->symbol_count; left != 0; ++symbol, --left) {
        if (symbol->active)
            func_01E9B3E8(symbol->name, symbol->key);
    }
    snDllCacheFlush();
    snAllBreaksIn();
    if (notify == 0)
        snNotifyDebugger();
    else if (notify == 1)
        printf("###DLL:Unloaded %08x\n", index);
    return 0;
}
