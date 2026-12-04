/* Fill a SIF command header and submit the packet and optional payload. */
/* USA boot. The sdk991111 route links all 308 bytes of the span with 22
 * different words, starting at byte +0x5A. Reconcile the wrapper contracts
 * and recover the indexed transfer store order.
 */
typedef struct CommandPacket {
    union {
        unsigned int word;
        unsigned char packet_size;
    } sizes;
    void *destination;
    unsigned int command;
    unsigned int extra;
} CommandPacket;

typedef struct CommandTransfer {
    const void *source;
    void *destination;
    int size;
    int attributes;
} CommandTransfer;

extern void *D_01FE3EA0;
extern void sceSifWriteBackDCache(void *start, int size);
extern int _sceSifSetDma(void *transfers, int count);
extern int _isceSifSetDma(void *transfers, int count);

int func_01ED39D8(unsigned int command, int mode, CommandPacket *packet,
                  int packet_size, void *source, void *destination, int size)
{
    CommandTransfer transfers[2];
    int count;

    if ((unsigned int)packet_size - 16 > 96)
        return 0;

    count = 0;
    if (size > 0) {
        packet->destination = destination;
        packet->sizes.word = packet->sizes.packet_size | ((unsigned int)size << 8);
        transfers[0].source = source;
        transfers[0].destination = destination;
        transfers[0].size = size;
        transfers[0].attributes = 0;
        count = 1;
        if (mode & 4)
            sceSifWriteBackDCache(source, size);
    } else {
        packet->destination = 0;
        packet->sizes.word = packet->sizes.packet_size;
    }

    transfers[count].source = packet;
    transfers[count].destination = D_01FE3EA0;
    transfers[count].size = packet_size;
    packet->command = command;
    packet->sizes.packet_size = packet_size;
    transfers[count].attributes = 0x44;
    sceSifWriteBackDCache(packet, packet_size);
    count++;
    if (mode & 1)
        return _isceSifSetDma(transfers, count);
    return _sceSifSetDma(transfers, count);
}
