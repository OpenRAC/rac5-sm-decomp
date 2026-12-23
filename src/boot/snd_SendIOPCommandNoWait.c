/* RAC5 role
 * Symbol: snd_SendIOPCommandNoWait
 * Name: snd_SendIOPCommandNoWait
 * Kind: recovered
 * Subsystem: Sound driver / Commands
 * Confidence: high
 * Behavior: Sends a command to the sound driver on the I/O processor without
 *   waiting for its result. A command without data and callback goes out at
 *   once when no batch is held and no reply is pending. Any other command is
 *   appended to the current batch buffer as two 16-bit words, the number and
 *   the length, followed by the data, padded to four bytes. Command 0x68
 *   carries 12 bytes and a separate block. The callback and its argument are
 *   stored in the slot of the command and snd_PostMessage counts the entry.
 *   While the batch holds 256 commands or has too little room it flushes the
 *   pending commands and tries again. A packet over 512 bytes prints an error
 *   and stops in an endless loop.
 * Evidence: The boot symbol table names this address and the globals
 *   gCommandFillBuffer, gCaching and gSndCommandReturnDefPtr. The immediate
 *   path calls sceSifCallRpc with the command number, and the messages printed
 *   name the function and the case of a too large command.
 * Scope: SCUS_976.15, BOOT 0x01E953C8, one placement
 */

/* USA boot 0x01E953C8, 912 bytes. */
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
extern int gCaching;
extern int gPrefs_Silent;
extern struct {
    int value;
} gCommandFillBuffer;
extern int *gSndCommandBuffePtr[2];
extern int gCommandBuffeBytesAvail[2];
extern SndCallback *gSndCommandReturnDefPtr[2];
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
    int attempts;
    int restore_hold = 0;
    unsigned char *packet;
    int i;

    if (!gCaching && !gCommBusy && !length && !callback) {
        snd_PrepareReturnBuffer(gSyncBuffer, 1);
        while (sceSifCheckStatRpc(snd_rpc_record)) {
            if (!gPrefs_Silent)
                printf(snd_rpc_busy_msg);
            snd_FlushSoundCommands();
            FlushCache(0);
        }
        sceSifCallRpc(snd_rpc_record, command, 1, 0, 0, gSyncBuffer, 12, 0, 0);
        return;
    }

    packet_size = length + 4;
    attempts = 0;
    if (packet_size & 3) {
        packet_size += 4 - packet_size % 4;
    }
    if (packet_size > 512) {
        printf(D_01F20718);
        for (;;)
            ;
    }
    while (*gSndCommandBuffePtr[gCommandFillBuffer.value] == 256 || gCommandBuffeBytesAvail[gCommandFillBuffer.value] < packet_size) {
        if (gCaching) {
            gCaching = 0;
            restore_hold = 1;
        }
        snd_FlushSoundCommands();
        if (attempts == 1 && !gPrefs_Silent)
            printf(D_01F20740, gCommandFillBuffer.value, *gSndCommandBuffePtr[gCommandFillBuffer.value]);
        ++attempts;
    }
    if (attempts && !gPrefs_Silent)
        printf(D_01F207A0, attempts);
    if (restore_hold)
        gCaching = 1;

    packet = (unsigned char *)gSndCommandBuffePtr[gCommandFillBuffer.value] + 0x1000 - gCommandBuffeBytesAvail[gCommandFillBuffer.value];
    *(unsigned short *)packet = command;
    packet += 2;
    *(unsigned short *)packet = length;
    packet += 2;
    if (command != 0x68) {
        for (i = 0; i < length; ++i)
            packet[i] = ((const unsigned char *)data)[i];
    } else {
        const SndExtendedCommand *extended = data;
        for (i = 0; i < 12; ++i)
            packet[i] = ((const unsigned char *)data)[i];
        memcpy(packet + 12, extended->data, extended->size);
    }

    gCommandBuffeBytesAvail[gCommandFillBuffer.value] -= packet_size;
    gSndCommandReturnDefPtr[gCommandFillBuffer.value][*gSndCommandBuffePtr[gCommandFillBuffer.value]].function = callback;
    gSndCommandReturnDefPtr[gCommandFillBuffer.value][*gSndCommandBuffePtr[gCommandFillBuffer.value]].argument = argument;
    snd_PostMessage();
}
