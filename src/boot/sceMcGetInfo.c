/* RAC5 role
 * Symbol: sceMcGetInfo
 * Name: sceMcGetInfo
 * Kind: recovered
 * Subsystem: Memory card / Library
 * Confidence: high
 * Behavior: Starts the memory card request that reports the type, the free
 *   space and the format state of a card. Returns -100 when the library is not
 *   set up and -200 when another request is running. Otherwise it fills the
 *   request record and calls function 1 of the card service without waiting. A
 *   failed call releases the semaphore and returns -91; a started one stores 1
 *   as the pending request and returns 0. The three result pointers are kept
 *   for the end of the request, and zero leaves a value out.
 * Evidence: The boot symbol table names this address. The other card
 *   functions use the same client MC_CLIENT, the semaphore MC_SEMA and the
 *   pending request MC_STATUS with their own function numbers. func_01EC45A0
 *   is the function that runs at the end; it copies the reply in MC_XFER to
 *   the three pointers and signals the semaphore.
 * Scope: SCUS_976.15, BOOT 0x01EC45F8, one placement
 */

/* USA boot 0x01EC45F8, 380 bytes. */
typedef struct {
    unsigned char reserved_00[0x24];
    int is_initialized;
} MemoryCardRpcClient;

typedef struct {
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    void *unk1C;
} McInfoParam;

extern MemoryCardRpcClient MC_CLIENT;
extern int MC_SEMA[];
extern int MC_STATUS;
extern McInfoParam MC_INFO;
extern char MC_XFER[];
extern int MC_OUTBUF[];
extern int G_INFO2C[];
extern int G_INFO30[];
extern int G_INFO34[];
extern int PollSema(int);
extern int SignalSema(int);
extern int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);
extern int sceSifWriteBackDCache(void *, int);
extern void func_01EC45A0(void *reply);

int sceMcGetInfo(int arg0, int arg1, int arg2, int arg3, int arg4) {
    int rpc_result;

    if (MC_CLIENT.is_initialized == 0) {
        return -0x64;
    }
    if (PollSema(MC_SEMA[0]) < 0) {
        return -0xC8;
    }
    MC_INFO.unk04 = arg0;
    MC_INFO.unk08 = arg1;
    MC_INFO.unk1C = MC_XFER;
    if (arg2 != 0) {
        MC_INFO.unk14 = 1;
    } else {
        MC_INFO.unk14 = 0;
    }
    if (arg3 != 0) {
        MC_INFO.unk10 = 1;
    } else {
        MC_INFO.unk10 = 0;
    }
    if (arg4 != 0) {
        MC_INFO.unk0C = 1;
    } else {
        MC_INFO.unk0C = 0;
    }
    G_INFO2C[0] = arg2;
    G_INFO30[0] = arg3;
    G_INFO34[0] = arg4;
    sceSifWriteBackDCache(MC_XFER, 0xC0);
    rpc_result = sceSifCallRpc(&MC_CLIENT, 1, 1, &MC_INFO, 0x30, MC_OUTBUF, 4,
                               (void *)func_01EC45A0, MC_XFER);
    if (rpc_result != 0) {
        SignalSema(MC_SEMA[0]);
        return -0x5B;
    }
    MC_STATUS = 1;
    return 0;
}
