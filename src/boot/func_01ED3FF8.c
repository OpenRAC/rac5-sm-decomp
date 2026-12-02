/* USA boot [0x01ED3FF8, 0x01ED4014), 28 bytes.
 * The pinned -O2 -G0 route and isolated SN link reproduce the complete body.
 * The following zero word is linker alignment. The release clears the
 * request sequence and busy bit while preserving the other flags.
 */

struct SifRequest {
    unsigned int header[4];
    unsigned int flags;
    unsigned int self_address;
    int request_id;
    unsigned int client_address;
    int service;
    unsigned char payload_24[0x1c];
};

void func_01ED3FF8(struct SifRequest *request)
{
    request->flags &= ~1U;
    request->request_id = 0;
}
