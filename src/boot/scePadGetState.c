/* RAC5 role
 * Symbol: scePadGetState
 * Name: scePadGetState
 * Kind: recovered
 * Subsystem: Input / Pad library
 * Confidence: high
 * Behavior: Returns the state of a pad port. Returns 0x63 for a port that is
 *   not open and 5 instead of 6 while the pad is still in mode 2.
 * Evidence: The boot symbol table names this address. func_01EA3E08 copies the
 *   newest packet, whose state and mode stand at offsets 0x70 and 0x71.
 * Scope: SCUS_976.15, BOOT 0x01EA3FD8, one placement
 */

/* USA boot 0x01EA3FD8, 120 bytes. The packet is viewed as bytes: with the word
 * members of src/boot/func_01EA3E08.c the compiler joins the two byte tests,
 * which the retail code keeps apart.
 */
typedef struct PadPacket {
    unsigned char data[0x70];
    unsigned char state;
    unsigned char mode;
    unsigned char tail[0x0e];
} PadPacket;

typedef struct PadSlot {
    PadPacket *packets;
    int unknown04[3];
    int open;
    int unknown14[2];
} PadSlot;

extern PadSlot D_01FD3650[2][4];
extern PadPacket *func_01EA3E08(int port, int slot, PadPacket *snapshot);

int scePadGetState(int port, int slot)
{
    PadPacket packet;

    if (D_01FD3650[port][slot].open == 0)
        return 0x63;
    func_01EA3E08(port, slot, &packet);
    if (packet.state == 6 && packet.mode == 2)
        return 5;
    return packet.state;
}
