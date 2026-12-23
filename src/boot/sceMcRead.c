/* RAC5 role
 * Symbol: sceMcRead
 * Name: sceMcRead
 * Kind: recovered
 * Subsystem: Memory card / Library
 * Confidence: high
 * Behavior: Starts the memory card request that reads bytes from a file into
 *   a buffer. Returns -100 when the library is not set up and -200 when
 *   another request is running. Otherwise it fills the request record and
 *   calls function 5 of the card service without waiting. A failed call
 *   releases the semaphore and returns -91; a started one stores 5 as the
 *   pending request and returns 0. The buffer and the reply are written back
 *   from the cache first.
 * Evidence: The boot symbol table names this address. The other card
 *   functions use the same client MC_CLIENT, the semaphore MC_SEMA and the
 *   pending request MC_STATUS with their own function numbers. func_01EC4198
 *   is the function that runs at the end; it copies the unaligned first and
 *   last bytes from the reply in MC_XFER and signals the semaphore.
 * Scope: SCUS_976.15, BOOT 0x01EC4248, one placement
 */

/* USA boot 0x01EC4248, 276 bytes. */
typedef struct {
    unsigned char reserved_00[0x24];
    int is_initialized;
} MemoryCardRpcClient;

typedef struct {
    int fd;
    int unk04;
    int unk08;
    int byte_count;
    int unk10;
    int unk14;
    void *dest;
    void *transfer;
} McReadParam;

extern MemoryCardRpcClient MC_CLIENT;
extern int MC_SEMA[];
extern int MC_STATUS;
extern McReadParam MC_INFO;
extern char MC_XFER[];
extern int MC_OUTBUF[];
extern int PollSema(int);
extern int SignalSema(int);
extern int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);
extern int sceSifWriteBackDCache(void *, int);
extern void func_01EC4198(void *argument);

int sceMcRead(int fd, void *buf, int count) {
    McReadParam *request;
    int rpc_result;

    if (MC_CLIENT.is_initialized == 0) {
        return -0x64;
    }
    if (PollSema(MC_SEMA[0]) < 0) {
        return -0xC8;
    }
    request = &MC_INFO;
    request->fd = fd;
    request->dest = buf;
    request->byte_count = count;
    request->transfer = MC_XFER;
    sceSifWriteBackDCache(buf, count);
    sceSifWriteBackDCache(MC_XFER, 0xC0);
    rpc_result = sceSifCallRpc(&MC_CLIENT, 5, 1, request, 0x30, MC_OUTBUF, 4,
                               (void *)func_01EC4198, MC_XFER);
    if (rpc_result != 0) {
        SignalSema(MC_SEMA[0]);
        return -0x5B;
    }
    MC_STATUS = 5;
    return 0;
}
