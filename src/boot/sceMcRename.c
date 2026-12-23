/* RAC5 role
 * Symbol: sceMcRename
 * Name: sceMcRename
 * Kind: recovered
 * Subsystem: Memory card / Library
 * Confidence: high
 * Behavior: Starts the memory card request that gives a file a new name.
 *   Returns -100 when the library is not set up, -200 when another request is
 *   running, and -210 for an empty old name or a missing new one. Otherwise it
 *   fills the request record and calls function 14 of the card service without
 *   waiting. A failed call releases the semaphore and returns -91; a started
 *   one stores 19 as the pending request and returns 0. The new name is copied
 *   to a buffer of its own, and the request record points to its entry.
 * Evidence: The boot symbol table names this address. The other card
 *   functions use the same client MC_CLIENT, the semaphore MC_SEMA and the
 *   pending request MC_STATUS with their own function numbers. func_01EC3DC0
 *   is the function that the I/O processor link calls at the end; it signals
 *   the semaphore.
 * Scope: SCUS_976.15, BOOT 0x01EC4B88, one placement
 */

/* USA boot 0x01EC4B88, 344 bytes. */
typedef struct {
    unsigned char reserved_00[0x24];
    int is_initialized;
} MemoryCardRpcClient;

typedef struct {
    int port;
    int slot;
    int flags;
    int unk0C;
    void *unk10;
    char name[0x400];
} MemoryCardRenameParam;

extern MemoryCardRpcClient MC_CLIENT;
extern int MC_SEMA[];
extern int MC_STATUS;
extern MemoryCardRenameParam MC_DIR;
extern char MC_RENAME_BUF[];
extern char MC_RENAME_NAME[];
extern int MC_OUTBUF[];
extern int PollSema(int);
extern int SignalSema(int);
extern int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);
extern char *strncpy(char *, const char *, unsigned int);
extern int FlushCache(int);
extern void func_01EC3DC0(void);

int sceMcRename(int port, int slot, char *name1, char *name2) {
    MemoryCardRenameParam *request;
    int rpc_result;

    if (MC_CLIENT.is_initialized == 0) {
        return -0x64;
    }
    if (PollSema(MC_SEMA[0]) < 0) {
        return -0xC8;
    }
    if (name1 == 0 || name1[0] == 0 || name2 == 0) {
        SignalSema(MC_SEMA[0]);
        return -0xD2;
    }
    request = &MC_DIR;
    request->port = port;
    request->slot = slot;
    request->flags = 0x10;
    strncpy(request->name, name1, 0x3FF);
    request->name[0x3FF] = 0;
    strncpy(MC_RENAME_NAME, name2, 0x20);
    request->unk10 = MC_RENAME_NAME - 0x20;
    FlushCache(0);
    rpc_result = sceSifCallRpc(&MC_CLIENT, 0xE, 1, request, 0x414, MC_OUTBUF, 4,
                               (void *)func_01EC3DC0, 0);
    if (rpc_result != 0) {
        SignalSema(MC_SEMA[0]);
        return -0x5B;
    }
    MC_STATUS = 0x13;
    return 0;
}
