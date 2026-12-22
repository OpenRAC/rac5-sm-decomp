/* RAC5 role
 * Symbol: func_01EA43A0
 * Name: RequestPadServerValue
 * Kind: inferred
 * Subsystem: Input / Pad server
 * Confidence: medium
 * Behavior: Sends command 0x12 to the pad server with the shared request
 *   buffer. Returns the word at offset 12 of the reply, or 0 when the call
 *   fails.
 * Evidence: scePadInit calls this body. sceSifCallRpc uses the same 0x80-byte
 *   buffer pad_act_req for request and reply. What the returned value means
 *   still needs evidence.
 * Scope: SCUS_976.15, BOOT 0x01EA43A0, one placement
 */

/* USA boot 0x01EA43A0, 100 bytes. The buffer is viewed as a reply record. */
struct PadReply {
    int command;
    int reserved[2];
    int result;
};

extern int pad_act_req;
extern int pad_act_client[];
extern int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);

int func_01EA43A0(void)
{
    struct PadReply *reply = (struct PadReply *)&pad_act_req;

    reply->command = 0x12;
    if (sceSifCallRpc(pad_act_client, 1, 0, reply, 0x80, reply, 0x80, 0, 0) < 0)
        return 0;
    return reply->result;
}
