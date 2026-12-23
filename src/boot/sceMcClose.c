/* RAC5 role
 * Symbol: sceMcClose
 * Name: sceMcClose
 * Kind: recovered
 * Subsystem: Memory card / Library
 * Confidence: high
 * Behavior: Starts the memory card request that closes a file. Returns -100
 *   when the library is not set up and -200 when another request is running.
 *   Otherwise it fills the request record and calls function 3 of the card
 *   service without waiting. A failed call releases the semaphore and returns
 *   -91; a started one stores 3 as the pending request and returns 0.
 * Evidence: The boot symbol table names this address. The other card
 *   functions use the same client MC_CLIENT, the semaphore MC_SEMA and the
 *   pending request MC_STATUS with their own function numbers. func_01EC3DC0
 *   is the function that the I/O processor link calls at the end; it signals
 *   the semaphore.
 * Scope: SCUS_976.15, BOOT 0x01EC3FF8, one placement
 */

/* USA boot 0x01EC3FF8, 188 bytes. */
typedef struct {
    unsigned char reserved_00[0x24];
    int is_initialized;
} MemoryCardRpcClient;

extern MemoryCardRpcClient MC_CLIENT;
extern int MC_SEMA[];
extern int MC_STATUS;
extern int MC_REQ[];
extern int MC_OUTBUF[];
extern int PollSema(int);
extern int SignalSema(int);
extern int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);
extern void func_01EC3DC0(void);

int sceMcClose(int file_descriptor) {
    int rpc_result;

    if (MC_CLIENT.is_initialized == 0) {
        return -0x64;
    }
    if (PollSema(MC_SEMA[0]) < 0) {
        return -0xC8;
    }
    MC_REQ[0] = file_descriptor;
    rpc_result = sceSifCallRpc(&MC_CLIENT, 3, 1, MC_REQ, 0x30, MC_OUTBUF, 4,
                               (void *)func_01EC3DC0, 0);
    if (rpc_result != 0) {
        SignalSema(MC_SEMA[0]);
        return -0x5B;
    }
    MC_STATUS = 3;
    return 0;
}
