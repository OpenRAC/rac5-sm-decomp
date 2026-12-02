/*
 * USA SCUS_976.15 boot snd_SendIOPCommandAndWait at 0x01E95170.
 * 600-byte retail body, measured with pinned -O2 -G0 and the pinned GNU
 * assembler.
 * Exact isolated SN link over the complete body. Promotion requires caller
 * contract reconciliation and the complete boot gate.
 */

typedef struct {
    unsigned int words[2];
    unsigned int size;
    const void *payload;
} ExternalCommand;

extern unsigned int gCommBusy;
extern int gPrefs_Silent;
extern int snd_batch_hold;
extern int batch_current;
extern int *batch_counts[2];
extern unsigned char snd_rpc_record[];
extern char snd_rpc_busy_msg[];
extern const char D_01F206D0[];
extern unsigned char gSyncSendBuffer[512];
extern int gSyncBuffer[];

extern int printf(const char *, ...);
extern void *memcpy(void *, const void *, unsigned int);
extern void FlushCache(int);
extern int snd_FlushSoundCommands(void);
extern void snd_SendCurrentBatch(void);
extern void snd_PrepareReturnBuffer(int *, int);
extern int snd_GotReturns(void);
extern int sceSifCheckStatRpc(int *);
extern int sceSifCallRpc(void *, unsigned int, unsigned int, void *, int,
                         void *, int, void (*)(void *), void *);

int snd_SendIOPCommandAndWait(unsigned int command, int send_size, const void *data)
{
    const unsigned char *bytes = data;
    int i;
    int reply;

    if (command != 0x68) {
        for (i = 0; i < send_size; ++i)
            gSyncSendBuffer[i] = bytes[i];
    } else {
        const ExternalCommand *external = data;
        if (external->size + 12 > 512) {
            printf(D_01F206D0);
            for (;;) {
            }
        }
        for (i = 0; i < 12; ++i)
            gSyncSendBuffer[i] = bytes[i];
        memcpy(gSyncSendBuffer + 12, external->payload, external->size);
    }

    while (gCommBusy) {
        snd_FlushSoundCommands();
        FlushCache(0);
    }
    snd_PrepareReturnBuffer(gSyncBuffer, 1);
    while (sceSifCheckStatRpc((int *)snd_rpc_record)) {
        if (!gPrefs_Silent)
            printf(snd_rpc_busy_msg);
        snd_FlushSoundCommands();
        FlushCache(0);
    }

    if (send_size) {
        sceSifCallRpc(snd_rpc_record, command, 1, gSyncSendBuffer, send_size,
                      gSyncBuffer, 12, 0, 0);
    } else {
        sceSifCallRpc(snd_rpc_record, command, 1, 0, 0,
                      gSyncBuffer, 12, 0, 0);
    }

    while (!snd_GotReturns()) {
    }
    reply = gSyncBuffer[1];
    if (*batch_counts[batch_current] && !snd_batch_hold)
        snd_SendCurrentBatch();
    return reply;
}
