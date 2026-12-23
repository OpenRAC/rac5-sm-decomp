/* RAC5 role
 * Symbol: RAD_IOPRegisterSoundCallback
 * Name: RAD_IOPRegisterSoundCallback
 * Kind: recovered
 * Subsystem: RAD I/O processor link / Sound
 * Confidence: high
 * Behavior: Puts a sound callback at the head of the list of its channel
 *   with interrupts disabled and marks it active. When the list was empty
 *   before, it repeats command 4 with the enable flag and the channel handle
 *   until the send succeeds. Returns 1, or 0 when the link is closed, no
 *   function is set or the channel has no handle.
 * Evidence: The boot symbol table names this address.
 *   RAD_IOPUnregisterSoundCallback takes the same record off the same lists
 *   and sends command 4 with the flag cleared. DIntr and EIntr guard the list.
 *   The first three words of the packet belong to the SIF command header.
 * Scope: SCUS_976.15, BOOT 0x01EAF230, one placement
 */

/* USA boot 0x01EAF230, 444 bytes. The reply handler func_01EAE848 changes
 * the state, the links and the ready word D_01FD3D2C at interrupt time and
 * raises D_01EFC168 while it runs, so these are volatile, as in
 * RAD_IOPUnregisterSoundCallback.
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
extern int D_01FD4108[2];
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

int RAD_IOPRegisterSoundCallback(struct RadSoundCallback *callback)
{
    int old;
    int was_empty;

    if (D_01EFC160 && callback->callback && D_01FD4108[callback->channel]) {
        old = DIntr();
        was_empty = D_01FD3DC8[callback->channel].next == &D_01FD3E08[callback->channel];
        callback->state = 1;
        callback->next = D_01FD3DC8[callback->channel].next;
        D_01FD3DC8[callback->channel].next = callback;
        callback->next->prev = callback;
        callback->prev = &D_01FD3DC8[callback->channel];
        if (old)
            EIntr();
        if (was_empty) {
            while (!SendSoundCommand(callback->channel, 1, D_01FD4108[callback->channel]))
                ;
        }
        return 1;
    }
    return 0;
}
