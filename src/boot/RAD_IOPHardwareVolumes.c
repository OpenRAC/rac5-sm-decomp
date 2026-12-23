/* RAC5 role
 * Symbol: RAD_IOPHardwareVolumes
 * Name: RAD_IOPHardwareVolumes
 * Kind: recovered
 * Subsystem: RAD I/O processor link / Sound
 * Confidence: high
 * Behavior: Waits until the I/O processor side reports ready, fills command
 *   packet 5 with an enable flag and two pairs of left and right levels, and
 *   sends it. Uses the interrupt-safe send when D_01EFC168 is set. Tries up to
 *   32 times; returns 1 when the packet was queued and 0 otherwise.
 * Evidence: The boot symbol table names this address. D_01FD3D2C is the
 *   ready word that the open request also polls, and sceSifSendCmd and
 *   isceSifSendCmd receive the 0x24 byte packet. That the second pair drives
 *   the effect channel is inferred.
 * Scope: SCUS_976.15, BOOT 0x01EAF750, one placement
 */

/* USA boot 0x01EAF750, 280 bytes. The reply handler at 0x01EAE848, which
 * RAD_IOPStartUp registers, runs at interrupt time. It sets the ready word
 * D_01FD3D2C and raises D_01EFC168 while it runs, so both are volatile.
 */
struct HardwareVolumesPacket {
    unsigned int header[3];
    int command;
    int enable;
    int left;
    int right;
    int left_effect;
    int right_effect;
};

extern struct HardwareVolumesPacket D_01FD3C00;
extern volatile int D_01FD3D2C;
extern int D_01FD3D20;
extern volatile int D_01EFC168;
extern int sceSifSendCmd(int, void *, int, void *, void *, int);
extern int isceSifSendCmd(int, void *, int, void *, void *, int);

int RAD_IOPHardwareVolumes(int enable, int left, int right,
                           int left_effect, int right_effect)
{
    int attempt;
    int (*send)(int, void *, int, void *, void *, int);

    for (attempt = 0; attempt < 32; attempt++) {
        while (D_01FD3D2C == 0)
            ;
        D_01FD3C00.command = 5;
        D_01FD3C00.enable = enable;
        D_01FD3C00.left = left;
        D_01FD3C00.right = right;
        D_01FD3C00.left_effect = left_effect;
        D_01FD3C00.right_effect = right_effect;
        if (D_01EFC168)
            send = isceSifSendCmd;
        else
            send = sceSifSendCmd;
        if (send(D_01FD3D20, &D_01FD3C00, sizeof(D_01FD3C00), 0, 0, 0))
            return 1;
    }
    return 0;
}
