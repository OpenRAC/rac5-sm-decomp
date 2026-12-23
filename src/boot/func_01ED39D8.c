/* RAC5 role
 * Symbol: func_01ED39D8
 * Name: SendCommandPacket
 * Kind: descriptive
 * Subsystem: SIF / Commands
 * Confidence: high
 * Behavior: Sends a command packet to the other processor, with an optional
 *   block of data. Checks that the packet has 16 to 112 bytes, enters the
 *   sizes, the destination and the command in its head, writes the caches back
 *   and starts one or two transfers. Bit 0 of the mode selects the system call
 *   for interrupt handlers and bit 2 writes the caches back for the data.
 *   Returns the transfer number or 0.
 * Evidence: sceSifSendCmd passes mode 0 and isceSifSendCmd mode 1. The
 *   packet goes to the remote address in sif_cmd_buffer through _sceSifSetDma
 *   or _isceSifSetDma.
 * Scope: SCUS_976.15, BOOT 0x01ED39D8, one placement
 */

/* USA boot 0x01ED39D8, 308 bytes. */
typedef struct {
    unsigned int packet_size : 8;
    unsigned int data_size : 24;
    unsigned int destination;       /* 0x04 */
    unsigned int command;           /* 0x08 */
    unsigned int option;
} SifCommandHeader;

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
extern void sceSifWriteBackDCache(void *start, int size);
extern int _sceSifSetDma(void *transfers, int count);
extern int _isceSifSetDma(void *transfers, int count);

int func_01ED39D8(int command, int mode, SifCommandHeader *packet, int packet_size,
                  void *source, void *destination, int size)
{
    SifDmaTransfer transfer[2];
    int count;

    if ((unsigned int)(packet_size - 0x10) > 0x60)
        return 0;
    count = 0;
    if (size > 0) {
        transfer[count].source = (unsigned int)source;
        transfer[count].destination = (unsigned int)destination;
        transfer[count].size = size;
        transfer[count].mode = 0;
        packet->data_size = size;
        packet->destination = (unsigned int)destination;
        count++;
        if (mode & 4)
            sceSifWriteBackDCache(source, size);
    } else {
        packet->data_size = 0;
        packet->destination = 0;
    }
    transfer[count].source = (unsigned int)packet;
    transfer[count].destination = (unsigned int)sif_cmd_buffer.remote_buffer;
    transfer[count].size = packet_size;
    packet->packet_size = packet_size;
    packet->command = command;
    transfer[count].mode = 0x44;
    count++;
    sceSifWriteBackDCache(packet, packet_size);
    if (mode & 1)
        return _isceSifSetDma(transfer, count);
    return _sceSifSetDma(transfer, count);
}
