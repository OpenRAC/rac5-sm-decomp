/* Clear all module records and reset the individual slots before enabling use. */
typedef struct {
    void *heap;
    int dll;
    int active : 1;
    int padC;
    int thread;
    char rest[0x418 - 0x14];
} tMODULE;

extern tMODULE modules[8];
extern unsigned char higModuleSystemInitialized;
extern void module_remove_01E8F878(int id);
extern void *memset(void *area, int value, unsigned int count);

int module_init_01E8F7D8(void) {
    int id;
    memset(modules, 0, sizeof(modules));
    for (id = 0; id < 8; ++id) {
        module_remove_01E8F878(id);
    }
    higModuleSystemInitialized = 1;
    return 0;
}
