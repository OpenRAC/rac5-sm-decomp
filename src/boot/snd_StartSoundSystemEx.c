/* RAC5 role
 * Symbol: snd_StartSoundSystemEx
 * Name: snd_StartSoundSystemEx
 * Kind: recovered
 * Subsystem: Sound driver / Commands
 * Confidence: high
 * Behavior: Starts the sound driver. It sets up the two command and return
 *   buffers, binds the command and bank RPC servers on the IOP, clears the
 *   pending load callback, resets the first command words and the free byte
 *   counts, and sends the start command with the address of the statistics
 *   block and the mode. Bit 1 of the mode silences the driver messages. A
 *   failed bind prints an error and stops.
 * Evidence: The boot symbol table names this address. sceSifBindRpc binds
 *   services 0x123456 and 0x123457, snd_SendIOPCommandAndWait sends command 0.
 *   The meaning of the other mode bits is not known.
 * Scope: SCUS_976.15, BOOT 0x01E944A0, one placement
 */

/* USA boot 0x01E944A0, 604 bytes. */
struct SoundRpcClient {
    unsigned char reserved[0x24];
    int server;
};

struct SoundReturn {
    void (*callback)(int, long);
    int padding;
    long argument;
};

/* The start request gives the address of this block to the I/O processor, whose driver
 * writes both fields; they are volatile for that reason. */
struct SoundStats {
    volatile int active;
    int padding[3];
    volatile int error;
};

struct SoundStartRequest {
    struct SoundStats *stats;
    int mode;
};

extern int *gSndCommandBuffePtr[2];
extern int *gReturnValuesPtr[2];
extern struct SoundReturn *gSndCommandReturnDefPtr[2];
extern int gSndCommandBuffer1[];
extern int gSndCommandBuffer2[];
extern int gActualReturnValues1[];
extern int gActualReturnValues2[];
extern struct SoundReturn gSndCommandReturnDef1[];
extern struct SoundReturn gSndCommandReturnDef2[];
extern int gCommandBuffeBytesAvail[2];
extern int gPrefs_Silent;
extern int gLoadBusy;
extern struct SoundReturn gLoadReturnDef;
extern int gLoadReturnValue;
extern struct SoundStats gStats;
extern struct SoundRpcClient snd_rpc_record;
extern struct SoundRpcClient snd_bank_rpc_record;
extern const char D_01F20228[];
extern const char D_01F20250[];

extern void sceSifInitRpc(int mode);
extern int sceSifBindRpc(void *client, unsigned int service, int mode);
extern int printf(const char *format, ...);
extern int snd_SendIOPCommandAndWait(unsigned int command, int send_size, const void *data);

void snd_StartSoundSystemEx(int mode)
{
    struct SoundStartRequest request;
    int delay;

    gSndCommandBuffePtr[0] = gSndCommandBuffer1;
    gSndCommandBuffePtr[1] = gSndCommandBuffer2;
    gReturnValuesPtr[0] = gActualReturnValues1;
    gReturnValuesPtr[1] = gActualReturnValues2;
    gSndCommandReturnDefPtr[0] = gSndCommandReturnDef1;
    gSndCommandReturnDefPtr[1] = gSndCommandReturnDef2;
    if (mode & 2) {
        gPrefs_Silent = 1;
    } else {
        gPrefs_Silent = 0;
    }

    sceSifInitRpc(0);
    do {
        if (sceSifBindRpc(&snd_rpc_record, 0x123456, 0) < 0) {
            printf(D_01F20228, D_01F20250, 181);
            for (;;) {
            }
        }
        delay = 9999;
        do {
            delay--;
        } while (delay != -1);
    } while (snd_rpc_record.server == 0);

    gLoadBusy = 0;
    gLoadReturnDef.callback = 0;
    gLoadReturnDef.argument = 0;
    gLoadReturnValue = 0;

    do {
        if (sceSifBindRpc(&snd_bank_rpc_record, 0x123457, 0) < 0) {
            printf(D_01F20228, D_01F20250, 202);
            for (;;) {
            }
        }
        delay = 9999;
        do {
            delay--;
        } while (delay != -1);
    } while (snd_bank_rpc_record.server == 0);

    gStats.active = 0;
    gSndCommandBuffer1[0] = 0;
    gSndCommandBuffer2[0] = 0;
    gStats.error = 0;
    gCommandBuffeBytesAvail[0] = 0xFFC;
    gCommandBuffeBytesAvail[1] = 0xFFC;
    request.stats = &gStats;
    request.mode = mode;
    snd_SendIOPCommandAndWait(0, sizeof(request), &request);
}
