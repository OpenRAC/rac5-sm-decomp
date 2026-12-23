/* RAC5 role
 * Symbol: func_01ED34B8
 * Name: SetDmaWithInterruptPacket
 * Kind: descriptive
 * Subsystem: SIF / Commands
 * Confidence: medium
 * Behavior: Starts a list of transfers to the other processor and adds one
 *   more transfer that sends a fixed 16-byte command packet to its command
 *   buffer. Uses the system call for interrupt handlers when the last argument
 *   is not 0. Returns the transfer number, or 0 when the list has more than 31
 *   entries.
 * Evidence: isceSifSetDma and sceSifSetDma call this body once sceSifInitCmd
 *   has set sceSifDmaSuspendFlag. The packet is D_01F27780 with command
 *   0x80000004; what the receiver does with it is not established.
 * Scope: SCUS_976.15, BOOT 0x01ED34B8, one placement
 */

/* USA boot 0x01ED34B8, 200 bytes. */
typedef struct {
    unsigned int source;
    unsigned int destination;
    unsigned int size;
    unsigned int mode;
} SifDmaTransfer;

typedef struct {
    void *packet;
    void *unk4;
    void *remote_buffer;            /* 0x08 */
} SifCommandState;

extern SifCommandState sif_cmd_buffer;
extern const unsigned int D_01F27780[4];
extern void *memcpy(void *destination, const void *source, unsigned int size);
extern int _sceSifSetDma(void *transfers, int count);
extern int _isceSifSetDma(void *transfers, int count);

int func_01ED34B8(SifDmaTransfer *transfers, int count, int in_interrupt)
{
    SifDmaTransfer list[32];

    if (count < 32) {
        memcpy(list, transfers, count * sizeof(SifDmaTransfer));
        list[count].source = (unsigned int)D_01F27780;
        list[count].destination = (unsigned int)sif_cmd_buffer.remote_buffer;
        list[count].size = 0x10;
        list[count].mode = 0x44;
        count++;
        if (in_interrupt == 0)
            return _sceSifSetDma(list, count);
        return _isceSifSetDma(list, count);
    }
    return 0;
}
