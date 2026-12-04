/* USA boot 0x01E953C8. RPC immediate-send path and queued sound messages.
 * gnu-ee-trial with pinned. 944/912 linked bytes.
 * First differing word at +0x8. Recover the loop shape from the batch-state reloads and confirm the callback cookie type.
 */
typedef struct {
    void (*function)(int, long);
    int padding;
    long argument;
} SndCallback;

typedef struct {
    unsigned int words[2];
    unsigned int size;
    const void *data;
} SndExtendedCommand;

extern unsigned int gCommBusy;
extern int gSyncBuffer[];
extern int snd_batch_hold;
extern int snd_quiet_flag;
extern int batch_current;
extern int *batch_counts[2];
extern int batch_offsets[2];
extern SndCallback *batch_commands[2];
extern unsigned char snd_rpc_record[];
extern const char snd_rpc_busy_msg[];
extern const char D_01F20718[];
extern const char D_01F20740[];
extern const char D_01F207A0[];

extern void snd_PrepareReturnBuffer(int *, int);
extern int snd_FlushSoundCommands(void);
extern void snd_PostMessage(void);
extern void FlushCache(int);
extern int sceSifCheckStatRpc(void *);
extern int sceSifCallRpc(void *, unsigned int, unsigned int, void *, int,
                         void *, int, void *, void *);
extern int printf(const char *, ...);
extern void *memcpy(void *, const void *, unsigned int);

void snd_SendIOPCommandNoWait(int command, int length, const void *data,
                              void (*callback)(int, long), long argument)
{
    int packet_size;
    int attempts = 0;
    int restore_hold = 0;
    unsigned char *packet;
    int i;

    if (!snd_batch_hold && !gCommBusy && !length && !callback) {
        snd_PrepareReturnBuffer(gSyncBuffer, 1);
        while (sceSifCheckStatRpc(snd_rpc_record)) {
            if (!snd_quiet_flag)
                printf(snd_rpc_busy_msg);
            snd_FlushSoundCommands();
            FlushCache(0);
        }
        sceSifCallRpc(snd_rpc_record, command, 1, 0, 0, gSyncBuffer, 12, 0, 0);
        return;
    }

    packet_size = length + 4;
    if (packet_size & 3)
        packet_size = length + 8 - packet_size % 4;
    if (packet_size > 512) {
        printf(D_01F20718);
        for (;;)
            ;
    }
    while (*batch_counts[batch_current] == 256 || batch_offsets[batch_current] < packet_size) {
        if (snd_batch_hold) {
            snd_batch_hold = 0;
            restore_hold = 1;
        }
        snd_FlushSoundCommands();
        if (attempts == 1 && !snd_quiet_flag)
            printf(D_01F20740, batch_current, *batch_counts[batch_current]);
        ++attempts;
    }
    if (attempts && !snd_quiet_flag)
        printf(D_01F207A0, attempts);
    if (restore_hold)
        snd_batch_hold = 1;

    packet = (unsigned char *)batch_counts[batch_current] + (0x1000 - batch_offsets[batch_current]);
    ((unsigned short *)packet)[0] = command;
    ((unsigned short *)packet)[1] = length;
    packet += 4;
    if (command == 0x68) {
        const SndExtendedCommand *extended = data;
        for (i = 0; i < 12; ++i)
            packet[i] = ((const unsigned char *)data)[i];
        memcpy(packet + 12, extended->data, extended->size);
    } else {
        for (i = 0; i < length; ++i)
            packet[i] = ((const unsigned char *)data)[i];
    }

    batch_offsets[batch_current] -= packet_size;
    batch_commands[batch_current][*batch_counts[batch_current]].function = callback;
    batch_commands[batch_current][*batch_counts[batch_current]].argument = argument;
    snd_PostMessage();
}
