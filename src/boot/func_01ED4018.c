/* USA boot [0x01ED4018, 0x01ED4048), 48 bytes.
 * The pinned -O2 -G0 route and isolated SN link reproduce the complete body.
 * The indexed response selector and command handlers consume the packet
 * address from the response ring.
 */

struct SifRequest;
struct SifQueue;

struct SifResponsePacket {
    unsigned int words[16];
};

struct SifRpcData {
    int next_request_id;
    struct SifRequest *requests;
    int request_count;
    unsigned char unknown_0c[8];
    struct SifResponsePacket *response_ring;
    int response_count;
    struct SifResponsePacket *client_packets;
    int client_packet_count;
    int response_cursor;
    struct SifQueue *queue_head;
};

struct SifResponsePacket *func_01ED4018(struct SifRpcData *rpc)
{
    int slot = rpc->response_cursor % rpc->response_count;
    struct SifResponsePacket *packet = &rpc->response_ring[slot];
    rpc->response_cursor = slot + 1;
    return packet;
}
