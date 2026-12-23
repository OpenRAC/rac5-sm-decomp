/* RAC5 role
 * Symbol: func_01ED3F50
 * Name: AllocateRequestPacket
 * Kind: descriptive
 * Subsystem: SIF / Remote calls
 * Confidence: high
 * Behavior: Takes the first free packet of the request table with interrupts
 *   disabled, marks it as used with its index and gives it the next request
 *   number and its own address. Returns the packet, or 0 when all are used.
 * Evidence: sceSifBindRpc and sceSifCallRpc call this body with the shared
 *   state at 0x01FE58C0, and the body at 0x01ED3FF8 frees the packet. DIntr
 *   and EIntr surround the search. The counter skips a value after it passes
 *   1; the reason is not established.
 * Scope: SCUS_976.15, BOOT 0x01ED3F50, one placement
 */

/* USA boot 0x01ED3F50, 168 bytes. */
struct SifRequest {
    unsigned int header[4];
    unsigned int flags;             /* 0x10 */
    unsigned int self_address;      /* 0x14 */
    int request_id;                 /* 0x18 */
    unsigned int client_address;    /* 0x1C */
    int service;                    /* 0x20 */
    unsigned char payload_24[0x1C];
};

struct SifRpcData {
    int next_request_id;
    struct SifRequest *requests;    /* 0x04 */
    int request_count;              /* 0x08 */
};

extern int DIntr(void);
extern int EIntr(void);

struct SifRequest *func_01ED3F50(struct SifRpcData *rpc)
{
    struct SifRequest *request;
    int id;
    int i;

    DIntr();
    request = rpc->requests;
    for (i = 0; i < rpc->request_count; i++, request++) {
        if (!(request->flags & 1)) {
            request->flags = (i << 16) | 5;
            if (++rpc->next_request_id == 1)
                id = rpc->next_request_id++;
            else
                id = rpc->next_request_id;
            request->self_address = (unsigned int)request;
            request->request_id = id;
            EIntr();
            return request;
        }
    }
    EIntr();
    return 0;
}
