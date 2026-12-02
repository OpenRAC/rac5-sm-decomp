/* USA SCUS_976.15, 0x01E9BA80, 88-byte body.
 * Clears the matching module's registry entry and returns its index.
 * The registry count and its companion check word stay unchanged.
 */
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

int func_01E9BA80(struct snDllModule *module)
{
    unsigned int i;

    for (i = 0; i < SN_LOADED_RELMODS.count; i++) {
        if (SN_LOADED_RELMODS.records[i].module == module) {
            SN_LOADED_RELMODS.records[i].id = 0;
            SN_LOADED_RELMODS.records[i].module = 0;
            SN_LOADED_RELMODS.records[i].check = 0;
            return i;
        }
    }
    return -1;
}
