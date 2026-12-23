/* RAC5 role
 * Symbol: func_01ED4158
 * Name: RetryDataReply
 * Kind: descriptive
 * Subsystem: SIF / Remote calls
 * Confidence: high
 * Behavior: Alarm function: tries again to send the reply to a data request.
 *   Returns 0 when it was sent and 0x800, the time to the next attempt,
 *   otherwise.
 * Evidence: The body at 0x01ED4198 starts an alarm with this body when the
 *   first attempt fails. isceSifSendCmd sends command 0x80000008 with the
 *   source, the destination and the size from the packet.
 * Scope: SCUS_976.15, BOOT 0x01ED4158, one placement
 */

/* USA boot 0x01ED4158, 64 bytes. */
typedef struct {
    unsigned int header[4];
    unsigned int flags;             /* 0x10 */
    unsigned int self_address;      /* 0x14 */
    int request_id;                 /* 0x18 */
    void *client;                   /* 0x1C */
    union {                         /* 0x20: by command */
        struct {
            unsigned int command;
            void *source;
            void *destination;
            int size;
        } end;
        unsigned int words[8];
    } body;
} SifPacket;

extern int isceSifSendCmd(int command, void *packet, int packet_size,
                          void *source, void *destination, int size);

unsigned long func_01ED4158(int alarm, unsigned long time, unsigned long now, SifPacket *reply)
{
    if (isceSifSendCmd(0x80000008, reply, 0x40, reply->body.end.source,
                       reply->body.end.destination, reply->body.end.size) != 0)
        return 0;
    return 0x800;
}
