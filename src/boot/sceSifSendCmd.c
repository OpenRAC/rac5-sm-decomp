/* RAC5 role
 * Symbol: sceSifSendCmd
 * Name: sceSifSendCmd
 * Kind: recovered
 * Subsystem: SIF / Commands
 * Confidence: high
 * Behavior: Sends a command packet to the I/O processor, with an optional
 *   block of data. Returns the transfer number or 0.
 * Evidence: The boot symbol table names this address. It passes its
 *   arguments and the mode 0 to func_01ED39D8, which builds and starts the
 *   transfer; mode bit 0 selects the system call for interrupt handlers.
 * Scope: SCUS_976.15, BOOT 0x01ED3B10, one placement
 */

/* USA boot 0x01ED3B10, 60 bytes. */
extern int func_01ED39D8(int command, int mode, void *packet, int packet_size,
                         void *source, void *destination, int size);

int sceSifSendCmd(int command, void *packet, int packet_size, void *source, void *destination, int size) {
    return func_01ED39D8(command, 0, packet, packet_size, source, destination, size);
}
