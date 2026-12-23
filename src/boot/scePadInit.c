/* RAC5 role
 * Symbol: scePadInit
 * Name: scePadInit
 * Kind: recovered
 * Subsystem: Input / Pad library
 * Confidence: high
 * Behavior: Connects the pad library to its server. On the first call it
 *   binds the two remote services, trying again after a countdown until each
 *   one answers, and then compares the server version with 4. A different
 *   version returns 0 and can print both numbers. Otherwise it resets the port
 *   records, marks the library as ready and returns the result of that reset.
 * Evidence: The boot symbol table names this address. sceSifBindRpc binds
 *   services 0x80000100 and 0x80000101, func_01EA43A0 asks for the version,
 *   and func_01EA38A8 sends the setup request. The two messages name libpad
 *   and padman.irx.
 * Scope: SCUS_976.15, BOOT 0x01EA3710, one placement
 */

/* USA boot 0x01EA3710, 332 bytes. */
typedef struct SifClient {
    unsigned int header[9];
    void *server;                       /* 0x24 */
} SifClient;

extern int pad_initialized;
extern int D_01EFAF3C;                  /* nonzero: print the version numbers */
extern SifClient pad_act_client[2];

extern int sceSifBindRpc(SifClient *client, unsigned int service, int mode);
extern int func_01EA43A0(void);
extern int func_01EA38A8(int mode);
extern void scePrintf(const char *format, ...);

int scePadInit(int mode)
{
    int result;
    int version;
    int i;

    if (pad_initialized == 0) {
        for (;;) {
            sceSifBindRpc(&pad_act_client[0], 0x80000100, 0);
            if (pad_act_client[0].server != 0)
                break;
            for (i = 0x10000; i-- != 0;)
                ;
        }
        for (;;) {
            sceSifBindRpc(&pad_act_client[1], 0x80000101, 0);
            if (pad_act_client[1].server != 0)
                break;
            for (i = 0x10000; i-- != 0;)
                ;
        }
        version = func_01EA43A0();
        if ((version >> 8) != 4) {
            if (D_01EFAF3C != 0) {
                scePrintf("libpad: Module version mismatch ");
                scePrintf("[libpad.a = %d.%d, padman.irx = %d.%d]\n", 4, 0, version >> 8, version & 0xFF);
            }
            return 0;
        }
    }
    result = func_01EA38A8(mode);
    pad_initialized = 1;
    return result;
}
