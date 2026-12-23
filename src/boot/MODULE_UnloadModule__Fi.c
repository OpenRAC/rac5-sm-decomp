/* RAC5 role
 * Symbol: MODULE_UnloadModule__Fi
 * Name: MODULE_UnloadModule
 * Kind: recovered
 * Subsystem: Modules / Unload
 * Confidence: high
 * Behavior: Removes a loaded module whose thread has ended: unlinks its DLL,
 *   frees its memory and clears its entry in the table of eight modules.
 *   Returns 0, 0x80000001 for a bad number or a failed start, 0x80000007 when
 *   the module is not active and 0x8000000A while its thread exists.
 * Evidence: The boot symbol table names this address. snDllUnload receives
 *   the DLL handle of the entry, and its result is ignored. PS2HEAP_Free__FPv
 *   releases the block that held the module.
 * Scope: SCUS_976.15, BOOT 0x01E8F638, one placement
 */

/* USA boot 0x01E8F638, 196 bytes. */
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
extern int module_init_01E8F7D8(void);
extern void module_remove_01E8F878(int id);
extern int snDllUnload(int dll);
extern void PS2HEAP_Free__FPv(void *p);

int MODULE_UnloadModule__Fi(int id) {
    tMODULE *m;
    int act;

    if (!higModuleSystemInitialized && module_init_01E8F7D8() != 0) {
        return 0x80000001;
    }
    if ((unsigned int)id >= 8) {
        return 0x80000001;
    }
    m = &modules[id];
    act = m->active;
    if (!act) {
        return 0x80000007;
    }
    if (modules[id].thread != -1) {
        return 0x8000000A;
    }
    snDllUnload(modules[id].dll);
    PS2HEAP_Free__FPv(m->heap);
    module_remove_01E8F878(id);
    return 0;
}
