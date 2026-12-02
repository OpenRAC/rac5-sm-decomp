/* USA, snDllLoaded at 0x01E9BB58. Reconstructed from the retail boot.
 * The relocation helper rebases the module name, callbacks and optional
 * output address. The debugger registry has an eight-byte header followed
 * by 12-byte records containing the name, module pointer and checksum.
 * With sdk991111sq -O2 -G0 and Ps2EeAs, the isolated body is 316 of
 * 324 bytes, with 29 differing words starting at +0x30. Reopen once
 * the diagnostic record address and load lifetimes can be expressed
 * with the typed registry layout and the original call contract.
 */

struct snDllModule {
    unsigned char header[0x14];
    const char *name;
    void (*on_load)(void);
    void (*on_unload)(void);
    void *output_address;
    unsigned int output_present;
};

struct snDllEntry {
    const char *name;
    struct snDllModule *module;
    unsigned int checksum;
};

struct snDllRegistry {
    unsigned int count;
    unsigned int checksum;
    struct snDllEntry entries[1024];
};

extern int snDebugFlag;
extern struct snDllRegistry snDllTable;
extern const char snDllFormat[];
extern int func_1E9AD00(struct snDllModule *module);
extern int func_1E9B5A8(struct snDllModule *module, void *base);
extern int func_1E9B998(const char *name, struct snDllModule *module);
extern void snAllBreaksOut(void);
extern void snAllBreaksIn(void);
extern void snNotifyDebugger(void);
extern int printf(const char *format, ...);

int snDllLoaded(struct snDllModule *module, void **output)
{
    int result;
    int index;
    int status;

    if (output)
        *output = 0;
    result = func_1E9AD00(module);
    if (result)
        return result;

    snAllBreaksOut();
    result = func_1E9B5A8(module, module);
    if (result) {
        snAllBreaksIn();
        return result;
    }
    if (output && module->output_present)
        *output = module->output_address;

    index = func_1E9B998(module->name, module);
    status = index >= 0 ? 0 : 6;
    snAllBreaksIn();
    if (status)
        return status;

    if (snDebugFlag == 0)
        snNotifyDebugger();
    else if (snDebugFlag == 1) {
        const struct snDllEntry *entry = &snDllTable.entries[index];

        printf(snDllFormat, (unsigned int)index, (unsigned int)entry->name,
               (unsigned int)entry->module, entry->checksum, entry->name);
    }
    if (module->on_load)
        module->on_load();
    return 0;
}
