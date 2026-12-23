/* RAC5 role
 * Symbol: func_01ED7E98
 * Name: BindModuleService
 * Kind: descriptive
 * Subsystem: SIF / Module loading
 * Confidence: high
 * Behavior: Connects to the module service of the I/O processor on the first
 *   call, with a delay between attempts, and reads the 4-byte version text of
 *   the service. Returns 0, -1 when the binding fails or -0x10001 when the
 *   version call fails.
 * Evidence: sceSifStopModule and the body at 0x01ED8028 call this body
 *   before every request. It binds service 0x80000006 for the client
 *   D_01FE7500, and the body at 0x01ED7F98 compares the text in D_01FE7528.
 * Scope: SCUS_976.15, BOOT 0x01ED7E98, one placement
 */

/* USA boot 0x01ED7E98, 256 bytes. */
typedef struct {
    unsigned char reserved_00[0x24];
    void *server;                   /* 0x24 */
} SifClient;

typedef struct {
    char bytes[4];
} ModuleSignature;

extern int D_01EFEFF8;
extern SifClient D_01FE7500;
extern ModuleSignature D_01FE7300;
extern ModuleSignature D_01FE7528;
extern int sceSifBindRpc(SifClient *client, int service, int mode);
extern int sceSifCallRpc(void *client, int command, int mode, void *request,
                         int request_size, void *reply, int reply_size,
                         void (*completion)(void *), void *argument);

int func_01ED7E98(void)
{
    int delay;

    if (D_01EFEFF8 < 0) {
        for (;;) {
            if (sceSifBindRpc(&D_01FE7500, 0x80000006, 0) < 0)
                return -1;
            if (D_01FE7500.server != 0) {
                D_01EFEFF8 = 0;
                if (sceSifCallRpc(&D_01FE7500, 0xFF, 0, 0, 0, &D_01FE7300, 4, 0, 0) < 0)
                    return -0x10001;
                D_01FE7528 = D_01FE7300;
                return 0;
            }
            /* Wait before the next attempt. */
            for (delay = 0x100000; delay-- != 0; ) {
            }
        }
    }
    return 0;
}
