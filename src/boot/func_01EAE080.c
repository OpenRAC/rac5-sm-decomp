/* RAC5 role
 * Symbol: func_01EAE080
 * Name: SendOpenCommand
 * Kind: descriptive
 * Subsystem: RAD I/O processor link / Requests
 * Confidence: high
 * Behavior: Asks the I/O processor to open a file. Waits until the link is
 *   ready, copies the file name into a shared buffer, writes it back from the
 *   cache and sends command 1 with the name as extra data. Returns the result
 *   of the send.
 * Evidence: The queue function at 0x01EAE198 calls it with the name field of
 *   an open request. D_01EFC168 selects isceSifSendCmd while the reply handler
 *   runs. D_01FD4100 is the address of the buffer in I/O processor memory.
 * Scope: SCUS_976.15, BOOT 0x01EAE080, one placement
 */

/* USA boot 0x01EAE080, 280 bytes. The reply handler func_01EAE848 sets the
 * ready word D_01FD3D2C at interrupt time and raises D_01EFC168 while it runs,
 * so both are volatile. The name rad_packet_01FD3F80 is descriptive: the game
 * has no symbol for this packet.
 */
struct OpenPacket {
    unsigned int header[3];
    int command;
    void *buffer;
};

extern volatile int D_01EFC168;             /* nonzero while the reply handler runs */
extern unsigned int D_01FD3D20;
extern volatile int D_01FD3D2C;
extern struct OpenPacket rad_packet_01FD3F80;
extern char D_01FD4000[];
extern void *D_01FD4100;
extern void SyncDCache(void *begin, void *end);
extern int sceSifSendCmd(unsigned int, void *, int, void *, void *, int);
extern int isceSifSendCmd(unsigned int, void *, int, void *, void *, int);

static __inline__ int CopyString(char *to, const char *from)
{
    char *out = to;

    while ((*out = *from) != 0) {
        from++;
        out++;
    }
    return out - to;
}

int func_01EAE080(const char *name)
{
    int size;

    while (D_01FD3D2C == 0)
        ;
    rad_packet_01FD3F80.command = 1;
    rad_packet_01FD3F80.buffer = D_01FD4100;
    size = (CopyString(D_01FD4000, name) + 16) & ~15;
    SyncDCache(D_01FD4000, D_01FD4000 + size - 1);
    return (D_01EFC168 ? isceSifSendCmd : sceSifSendCmd)(D_01FD3D20, &rad_packet_01FD3F80, sizeof(rad_packet_01FD3F80),
                                                        D_01FD4000, D_01FD4100, size);
}
