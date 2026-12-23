/* RAC5 role
 * Symbol: snInitDllSystem
 * Name: snInitDllSystem
 * Kind: recovered
 * Subsystem: Runtime / SN modules
 * Confidence: high
 * Behavior: Empties the registry of loaded DLLs and writes its check word,
 *   copies one word of the main program's DLL header to the caller when a
 *   pointer is given, and sets the active flag of every symbol in the first
 *   module: 0 for kinds 0 and 1, 1 for kinds 2 to 4. Returns 0, or 7 when a
 *   symbol has an unknown kind.
 * Evidence: The boot symbol table names this address. SN_LOADED_RELMODS is
 *   the registry that func_01E9BA80 searches, and sn_dll_header_root is the
 *   header of the main program. What the copied word at offset 0x20 means to
 *   the caller is not established.
 * Scope: SCUS_976.15, BOOT 0x01E9BAD8, one placement
 */

/* USA boot 0x01E9BAD8, 124 bytes. */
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
    int result;
};

struct snDllRegistry {
    unsigned int count;
    unsigned int count_check;
};

extern struct snDllRegistry SN_LOADED_RELMODS;
extern struct snDllModule sn_dll_header_root;
extern struct snDllModule *D_01EFAEA4;

int snInitDllSystem(int *result)
{
    DllSymbol *symbol;
    unsigned int left;

    SN_LOADED_RELMODS.count = 0;
    SN_LOADED_RELMODS.count_check = 0x31415926;
    if (result)
        *result = sn_dll_header_root.result;
    symbol = D_01EFAEA4->symbols;
    for (left = D_01EFAEA4->symbol_count; left != 0; left--) {
        switch (symbol->kind) {
        default:
            return 7;
        case 0:
        case 1:
            symbol->active = 0;
            break;
        case 2:
        case 3:
        case 4:
            symbol->active = 1;
            break;
        }
        symbol++;
    }
    return 0;
}
