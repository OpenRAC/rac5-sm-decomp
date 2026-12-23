/* RAC5 role
 * Symbol: sceMcGetEntSpace
 * Name: sceMcGetEntSpace
 * Kind: recovered
 * Subsystem: Memory card / Library
 * Confidence: high
 * Behavior: Starts the memory card request that reports the free entries of
 *   a directory. It returns -100 when the library is not set up, -200 when
 *   another request is running and -210 for an empty path. Otherwise it copies
 *   port, slot and at most 1023 path characters into the request record and
 *   calls function 0x12 of the card service without waiting. A failed call
 *   releases the semaphore and returns -91, a started one stores 0x12 as the
 *   pending request and returns 0.
 * Evidence: The boot symbol table names this address. sceMcDelete and
 *   sceMcGetDir use the same client, semaphore, request record and completion
 *   callback func_01EC3DC0 with other function numbers.
 * Scope: SCUS_976.15, BOOT 0x01EC4DB0, one placement
 */

/* USA boot 0x01EC4DB0, 268 bytes. */
typedef struct {
    unsigned char reserved_00[0x24];
    int is_initialized;
} MemoryCardRpcClient;

typedef struct {
    int port;
    int slot;
    int flags;
    int maxent;
    int unk10;
    char name[0x400];
} MemoryCardNameParam;

extern MemoryCardRpcClient MC_CLIENT;
extern int MC_SEMA[];
extern int MC_STATUS;
extern MemoryCardNameParam MC_DIR;
extern int MC_OUTBUF[];
extern int PollSema(int);
extern int SignalSema(int);
extern int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);
extern char *strncpy(char *, const char *, unsigned int);
extern void func_01EC3DC0(void);

int sceMcGetEntSpace(int port, int slot, const char *path)
{
    int rpc_result;

    if (MC_CLIENT.is_initialized == 0) {
        return -0x64;
    }
    if (PollSema(MC_SEMA[0]) < 0) {
        return -0xC8;
    }
    if (path == 0 || path[0] == 0) {
        SignalSema(MC_SEMA[0]);
        return -0xD2;
    }
    MC_DIR.port = port;
    MC_DIR.slot = slot;
    strncpy(MC_DIR.name, path, 0x3FF);
    MC_DIR.name[0x3FF] = 0;
    rpc_result = sceSifCallRpc(&MC_CLIENT, 0x12, 1, &MC_DIR, 0x414, MC_OUTBUF, 4,
                               (void *)func_01EC3DC0, 0);
    if (rpc_result != 0) {
        SignalSema(MC_SEMA[0]);
        return -0x5B;
    }
    MC_STATUS = 0x12;
    return 0;
}
