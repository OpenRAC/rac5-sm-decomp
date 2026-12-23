/* RAC5 role
 * Symbol: func_01ED42C0
 * Name: RetryBindReply
 * Kind: descriptive
 * Subsystem: SIF / Remote calls
 * Confidence: high
 * Behavior: Alarm function: tries again to send the reply to a bind request.
 *   Returns 0 when it was sent and 0x800, the time to the next attempt,
 *   otherwise.
 * Evidence: The body at 0x01ED4300 starts an alarm with this body when the
 *   first attempt fails. isceSifSendCmd sends command 0x80000008 without data.
 * Scope: SCUS_976.15, BOOT 0x01ED42C0, one placement
 */

/* USA boot 0x01ED42C0, 64 bytes. */
extern int isceSifSendCmd(int command, void *packet, int packet_size,
                          void *source, void *destination, int size);

unsigned long func_01ED42C0(int alarm, unsigned long time, unsigned long now, void *reply)
{
    if (isceSifSendCmd(0x80000008, reply, 0x40, 0, 0, 0) != 0)
        return 0;
    return 0x800;
}
