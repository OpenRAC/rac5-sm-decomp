/* SCUS_976.15 boot 0x01E9B998. Scans the loaded-DLL table for a null module pointer and reuses
 * that slot, or appends a slot if the count is not 1024. Recompute the slot
 * check for both paths and update the count check only on append.
 * Isolated SN link under sdk991111, as=pinned, -O2 -G0: 224 linked bytes,
 * 56 differing words, first at +0x0.
 * Recover the distinct cursor and byte-offset lifetimes against DLL table accesses before another scheduling trial.
 */
struct snDllModule;

struct DllRegistryEntry {
    int module_id;
    struct snDllModule *module;
    unsigned int check;
};

struct DllRegistry {
    unsigned int count;
    unsigned int check;
    struct DllRegistryEntry entries[1024];
};

extern struct DllRegistry SN_LOADED_RELMODS;

int func_01E9B998(int module_id, struct snDllModule *module)
{
    unsigned int i;
    unsigned int count = SN_LOADED_RELMODS.count;
    struct DllRegistryEntry *entry = SN_LOADED_RELMODS.entries;

    for (i = 0; i < count; ++i, ++entry) {
        if (entry->module == 0)
            goto reuse;
    }

    if (SN_LOADED_RELMODS.count == 1024)
        return -1;

    i = SN_LOADED_RELMODS.count++;
    SN_LOADED_RELMODS.entries[i].module_id = module_id;
    SN_LOADED_RELMODS.entries[i].module = module;
    SN_LOADED_RELMODS.entries[i].check = (unsigned int)module_id ^
                                        (unsigned int)module ^ 0x31415926u;
    SN_LOADED_RELMODS.check = SN_LOADED_RELMODS.count ^ 0x31415926u;
    return i;

reuse:
    SN_LOADED_RELMODS.entries[i].module_id = module_id;
    entry->module = module;
    SN_LOADED_RELMODS.entries[i].check = (unsigned int)module_id ^
                                        (unsigned int)module ^ 0x31415926u;
    return i;
}
