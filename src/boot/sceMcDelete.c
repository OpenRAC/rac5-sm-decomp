/* RAC5 role
 * Symbol: sceMcDelete
 * Name: sceMcDelete
 * Kind: recovered
 * Subsystem: Memory card / Library
 * Confidence: high
 * Behavior: Starts the memory card request that deletes a file. Returns -100
 *   when the library is not set up, -200 when another request is running, and
 *   -210 for an empty name. Otherwise it fills the request record and calls
 *   function 15 of the card service without waiting. A failed call releases
 *   the semaphore and returns -91; a started one stores 15 as the pending
 *   request and returns 0. The name has at most 1023 characters.
 * Evidence: The boot symbol table names this address. The other card
 *   functions use the same client MC_CLIENT, the semaphore MC_SEMA and the
 *   pending request MC_STATUS with their own function numbers. func_01EC3DC0
 *   is the function that the I/O processor link calls at the end; it signals
 *   the semaphore.
 * Scope: SCUS_976.15, BOOT 0x01EC49A0, one placement
 */

/* USA boot 0x01EC49A0, 284 bytes. */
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
extern unsigned char MC_NAMEBUF[];
extern int MC_OUTBUF[];
extern int PollSema(int);
extern int SignalSema(int);
extern int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);
extern char *strncpy(char *, const char *, unsigned int);
extern void func_01EC3DC0(void);

int sceMcDelete(int port, int slot, char *name) {
    MemoryCardNameParam *request;
    int rpc_result;

    if (MC_CLIENT.is_initialized == 0) {
        return -0x64;
    }
    if (PollSema(MC_SEMA[0]) < 0) {
        return -0xC8;
    }
    if (name == 0 || name[0] == 0) {
        SignalSema(MC_SEMA[0]);
        return -0xD2;
    }
    strncpy((char *)MC_NAMEBUF, name, 0x3FF);
    request = (MemoryCardNameParam *)(MC_NAMEBUF - 0x14);
    request->port = port;
    request->slot = slot;
    request->name[0x3FF] = 0;
    request->flags = 0;
    rpc_result = sceSifCallRpc(&MC_CLIENT, 0xF, 1, request, 0x414, MC_OUTBUF, 4,
                               (void *)func_01EC3DC0, 0);
    if (rpc_result != 0) {
        SignalSema(MC_SEMA[0]);
        return -0x5B;
    }
    MC_STATUS = 0xF;
    return 0;
}
