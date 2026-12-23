/* RAC5 role
 * Symbol: MCPI_SendProgress__Fii
 * Name: MCPI_SendProgress
 * Kind: recovered
 * Subsystem: Module program / Messages
 * Confidence: high
 * Behavior: Sends a progress message with a number to a mailbox and returns
 *   the result of the send.
 * Evidence: The boot symbol table names this address. The message is the
 *   shared packet D_01EDC7E0 with the kind 0x40000004, the number and the mark
 *   0xABACAB. MBOX_Send__FiP12HigMsgPacket sends it, and its result stays the
 *   result of this body. func_01E8CC10 and WAD_DecompCallback__FPUc report the
 *   load of a WAD file with it.
 * Scope: SCUS_976.15, BOOT 0x01E64EB0, one placement
 */

/* USA boot 0x01E64EB0, 84 bytes. */
typedef struct {
    int word0;
    unsigned char byte4;
    unsigned char byte5;
    unsigned char byte6;
    unsigned char byte7;
    int payload[3];
} tHigMsgPacket;
extern tHigMsgPacket D_01EDC7E0;
extern int MBOX_Send__FiP12HigMsgPacket(int, tHigMsgPacket *);

int MCPI_SendProgress__Fii(int box, int progress) {
    tHigMsgPacket *packet = &D_01EDC7E0;
    int *payload = packet->payload;
    payload[1] = progress;
    payload[2] = 0xABACAB;
    packet->payload[0] = 0x40000004;
    packet->byte4 = 0;
    packet->byte5 = 0;
    packet->byte6 = 0;
    packet->byte7 = 0;
    return MBOX_Send__FiP12HigMsgPacket(box, packet);
}
