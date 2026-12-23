/* RAC5 role
 * Symbol: sceMcWrite
 * Name: sceMcWrite
 * Kind: recovered
 * Subsystem: Memory card / Library
 * Confidence: high
 * Behavior: Starts the memory card request that writes bytes to a file.
 *   Returns -100 when the library is not set up and -200 when another request
 *   is running. Otherwise it fills the request record and calls function 6 of
 *   the card service without waiting. A failed call releases the semaphore and
 *   returns -91; a started one stores 6 as the pending request and returns 0.
 *   The bytes in front of the first 16-byte boundary travel inside the request
 *   record.
 * Evidence: The boot symbol table names this address. The other card
 *   functions use the same client MC_CLIENT, the semaphore MC_SEMA and the
 *   pending request MC_STATUS with their own function numbers. func_01EC3DC0
 *   is the function that the I/O processor link calls at the end; it signals
 *   the semaphore.
 * Scope: SCUS_976.15, BOOT 0x01EC4360, one placement
 */

/* USA boot 0x01EC4360, 376 bytes. */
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
    int origin;
    char *data;
    int unk1C;
    unsigned char data2[0x400];
} McWriteParam;

extern MemoryCardRpcClient MC_CLIENT;
extern int MC_SEMA[];
extern int MC_STATUS;
extern McWriteParam MC_INFO;
extern int MC_OUTBUF[];
extern int PollSema(int);
extern int SignalSema(int);
extern int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);
extern int FlushCache(int);
extern void func_01EC3DC0(void);

int sceMcWrite(int fd, unsigned char *buf, int size) {
    unsigned int i;
    int root_off;
    int base;
    int rpc_result;

    if (MC_CLIENT.is_initialized == 0) {
        return -0x64;
    }
    if (PollSema(MC_SEMA[0]) < 0) {
        return -0xC8;
    }
    MC_INFO.fd = fd;
    if (size < 0x11) {
        MC_INFO.origin = size;
        MC_INFO.byte_count = 0;
        MC_INFO.data = 0;
    } else {
        base = (int)buf - 0x10;
        root_off = (((int)buf - 1) & 0xFFFFFFF0) - base;
        MC_INFO.byte_count = size - root_off;
        MC_INFO.origin = root_off;
        MC_INFO.data = buf + root_off;
    }
    for (i = 0; i < MC_INFO.origin; i++) {
        MC_INFO.data2[i] = buf[i];
    }
    FlushCache(0);
    rpc_result = sceSifCallRpc(&MC_CLIENT, 6, 1, &MC_INFO, 0x30, MC_OUTBUF, 4,
                               (void *)func_01EC3DC0, 0);
    if (rpc_result != 0) {
        SignalSema(MC_SEMA[0]);
        return -0x5B;
    }
    MC_STATUS = 6;
    return 0;
}
