/* RAC5 role
 * Symbol: RAD_IOPUnregisterSoundCallback
 * Name: RAD_IOPUnregisterSoundCallback
 * Kind: recovered
 * Subsystem: RAD I/O processor link / Sound
 * Confidence: high
 * Behavior: Removes a registered sound callback from the list of its channel
 *   with interrupts disabled and clears its state. When the list of the
 *   channel becomes empty it sends a command to the I/O processor until the
 *   send succeeds. Returns 0 when the link is not running or the callback is
 *   not registered, otherwise 1.
 * Evidence: The boot symbol table names this address. D_01EFC160 is the
 *   running flag, D_01FD3DC8 and D_01FD3E08 hold the list heads and tails per
 *   channel, and the packet D_01FD3B80 goes out through sceSifSendCmd or
 *   isceSifSendCmd.
 * Scope: SCUS_976.15, BOOT 0x01EAF3F0, one placement
 */

/* USA boot 0x01EAF3F0, 408 bytes. The reply handler at 0x01EAE848, which
 * RAD_IOPStartUp registers, runs at interrupt time. For a sound request it
 * walks the list of the channel, writes the first words of each playing record
 * and calls its callback, and it sets D_01FD3D2C and raises D_01EFC168 while it
 * runs. The state and the links of a record are volatile for that reason.
 */
struct RadSoundCallback {
    int fields00[3];
    volatile int state;
    unsigned int channel;
    int (*callback)(struct RadSoundCallback *);
    struct RadSoundCallback *volatile prev;
    struct RadSoundCallback *volatile next;
};

struct RadSoundPacket {
    unsigned int header[3];
    int command;
    unsigned int channel;
    int enabled;
    int handle;
};

extern int D_01EFC160;
extern volatile int D_01EFC168;
extern struct RadSoundPacket D_01FD3B80;
extern unsigned int D_01FD3D20;
extern volatile int D_01FD3D2C;
extern struct RadSoundCallback D_01FD3DC8[2];
extern struct RadSoundCallback D_01FD3E08[2];
extern int DIntr(void);
extern int EIntr(void);
extern int sceSifSendCmd(unsigned int, void *, int, void *, void *, int);
extern int isceSifSendCmd(unsigned int, void *, int, void *, void *, int);

static __inline__ int SendSoundCommand(unsigned int channel, int enabled, int handle)
{
    while (D_01FD3D2C == 0)
        ;
    D_01FD3B80.command = 4;
    D_01FD3B80.channel = channel;
    D_01FD3B80.enabled = enabled;
    D_01FD3B80.handle = handle;
    return (D_01EFC168 ? isceSifSendCmd : sceSifSendCmd)(D_01FD3D20, &D_01FD3B80, sizeof(D_01FD3B80), 0, 0, 0);
}

int RAD_IOPUnregisterSoundCallback(struct RadSoundCallback *callback)
{
    int old;
    int empty;
    unsigned int channel;

    if (D_01EFC160 && callback && (callback->state == 1 || callback->state == 2)) {
        old = DIntr();
        callback->state = 0;
        channel = callback->channel;
        callback->prev->next = callback->next;
        callback->next->prev = callback->prev;
        empty = D_01FD3DC8[channel].next == &D_01FD3E08[channel];
        if (old)
            EIntr();
        if (empty) {
            while (!SendSoundCommand(callback->channel, 0, 0))
                ;
        }
        return 1;
    }
    return 0;
}
