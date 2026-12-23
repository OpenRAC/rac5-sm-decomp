/* RAC5 role
 * Symbol: func_01EC52F8
 * Name: HandleCardServiceRequest
 * Kind: descriptive
 * Subsystem: Memory card / Library
 * Confidence: high
 * Behavior: Answers one request that the I/O processor sends to the main
 *   processor during a card operation. Writes the caches back for the
 *   4096-byte receive buffer. Function 1 checks the received pages with their
 *   error correction codes and copies them to the read target. Function 2
 *   appends the received bytes to the destination at D_01FE1600, both through
 *   the cache and uncached, and advances it. Stores the result in the packet
 *   and returns the packet.
 * Evidence: The body at 0x01EC4EC0 registers this body with
 *   sceSifRegisterRpc as the function of service 0x80000400 and then serves
 *   the requests in sceSifRpcLoop. The buffer D_01FDF600 is the receive buffer
 *   of that registration.
 * Scope: SCUS_976.15, BOOT 0x01EC52F8, one placement
 */

/* USA boot 0x01EC52F8, 192 bytes. */
typedef struct {
    int command;
    int result;             /* 0x04 */
    int unk8;
    int size;               /* 0x0C */
} CardReadPacket;

extern unsigned char D_01FDF600[0x1000];    /* data received from the card service */
extern unsigned char *D_01FE1600;           /* next destination of file data */
extern int func_01EC51C8(CardReadPacket *packet);
extern void sceSifWriteBackDCache(void *start, int size);
extern void *memcpy(void *destination, const void *source, unsigned int size);

void *func_01EC52F8(int function, CardReadPacket *packet, int size)
{
    int result = 0;

    sceSifWriteBackDCache(D_01FDF600, 0x1000);
    switch (function) {
    case 1:
        result = func_01EC51C8(packet);
        break;
    case 2:
        memcpy(D_01FE1600, D_01FDF600, packet->size);
        memcpy((void *)((unsigned int)D_01FE1600 | 0x20000000), D_01FDF600, packet->size);
        D_01FE1600 += packet->size;
        break;
    }
    packet->result = result;
    return packet;
}
