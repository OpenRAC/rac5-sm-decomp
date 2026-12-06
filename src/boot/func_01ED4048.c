/* Select a client response packet, falling back to the response ring. */
struct SifResponsePacket {
    unsigned int words[16];
};

struct SifRpcData {
    unsigned char before_client_packets[0x1C];
    struct SifResponsePacket *client_packets;
    int client_packet_count;
};

extern struct SifResponsePacket *func_01ED4018(struct SifRpcData *rpc);

struct SifResponsePacket *func_01ED4048(struct SifRpcData *rpc, int packet)
{
    if (packet < 0 || packet >= rpc->client_packet_count)
        return func_01ED4018(rpc);
    return &rpc->client_packets[packet];
}
