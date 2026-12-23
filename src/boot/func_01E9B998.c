/* RAC5 role
 * Symbol: func_01E9B998
 * Name: AddLoadedModule
 * Kind: descriptive
 * Subsystem: Module loader / Registry
 * Confidence: high
 * Behavior: Enters a loaded module in the registry of the debugger library.
 *   It uses the first record without a module, or a new record at the end, and
 *   stores the identifier, the module address and a check word made from both.
 *   A new record also updates the count and its check word. Returns the index,
 *   or -1 when 1024 records are in use.
 * Evidence: snDllLoaded calls it with the identifier and the address of the
 *   module and reports the index. func_01E9BA80 clears the same records in
 *   SN_LOADED_RELMODS.
 * Scope: SCUS_976.15, BOOT 0x01E9B998, one placement
 */

/* USA boot 0x01E9B998, 232 bytes. */
struct snDllModule;

struct snDllLoadRecord {
    unsigned int id;
    struct snDllModule *module;
    unsigned int check;
};

struct snDllRegistry {
    unsigned int count;
    unsigned int count_check;
    struct snDllLoadRecord records[1024];
};

extern struct snDllRegistry SN_LOADED_RELMODS;

int func_01E9B998(unsigned int id, struct snDllModule *module)
{
    unsigned int i;

    for (i = 0; i < SN_LOADED_RELMODS.count; i++) {
        if (SN_LOADED_RELMODS.records[i].module == 0) {
            SN_LOADED_RELMODS.records[i].id = id;
            SN_LOADED_RELMODS.records[i].module = module;
            SN_LOADED_RELMODS.records[i].check = id ^ (unsigned int)module ^ 0x31415926;
            return i;
        }
    }
    if (SN_LOADED_RELMODS.count == 1024)
        return -1;
    i = SN_LOADED_RELMODS.count++;
    SN_LOADED_RELMODS.records[i].id = id;
    SN_LOADED_RELMODS.records[i].module = module;
    SN_LOADED_RELMODS.records[i].check = id ^ (unsigned int)module ^ 0x31415926;
    SN_LOADED_RELMODS.count_check = SN_LOADED_RELMODS.count ^ 0x31415926;
    return i;
}
