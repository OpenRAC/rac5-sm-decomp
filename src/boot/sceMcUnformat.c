/* RAC5 role
 * Symbol: sceMcUnformat
 * Name: sceMcUnformat
 * Kind: recovered
 * Subsystem: Memory card / Library
 * Confidence: high
 * Behavior: Starts the memory card request that removes the format of a card
 *   in a port and slot. Returns -100 when the library is not set up and -200
 *   when another request is running. Otherwise it fills the request record and
 *   calls function 17 of the card service without waiting. A failed call
 *   releases the semaphore and returns -91; a started one stores 17 as the
 *   pending request and returns 0.
 * Evidence: The boot symbol table names this address. The other card
 *   functions use the same client MC_CLIENT, the semaphore MC_SEMA and the
 *   pending request MC_STATUS with their own function numbers. func_01EC3DC0
 *   is the function that the I/O processor link calls at the end; it signals
 *   the semaphore.
 * Scope: SCUS_976.15, BOOT 0x01EC4CE0, one placement
 */

/* USA boot 0x01EC4CE0, 204 bytes. */
typedef struct {
    unsigned char reserved_00[0x24];
    int is_initialized;
} MemoryCardRpcClient;

typedef struct {
    int reserved_00;
    int port;
    int slot;
} MemoryCardUnformatRequest;

extern MemoryCardRpcClient MC_CLIENT;
extern int MC_SEMA[];
extern int MC_STATUS;
extern MemoryCardUnformatRequest MC_REQ;
extern int MC_OUTBUF[];
extern int PollSema(int);
extern int SignalSema(int);
extern int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);
extern void func_01EC3DC0(void);

int sceMcUnformat(int port, int slot) {
    int rpc_result;

    if (MC_CLIENT.is_initialized == 0) {
        return -0x64;
    }
    if (PollSema(MC_SEMA[0]) < 0) {
        return -0xC8;
    }
    MC_REQ.port = port;
    MC_REQ.slot = slot;
    rpc_result = sceSifCallRpc(&MC_CLIENT, 0x11, 1, &MC_REQ, 0x30, MC_OUTBUF, 4,
                               (void *)func_01EC3DC0, 0);
    if (rpc_result != 0) {
        SignalSema(MC_SEMA[0]);
        return -0x5B;
    }
    MC_STATUS = 0x11;
    return 0;
}
