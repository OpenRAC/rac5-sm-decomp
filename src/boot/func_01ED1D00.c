/* SCUS_976.15 at 0x01ED1D00. The sdk991111 compiler and pinned GNU assembler
 * reproduce all 60 body bytes in an isolated SN link.
 * The handler stores the byte before advancing the write cursor. The cursor
 * wraps on equality with the end of the payload. The count increments on
 * every call, including when the cursor wraps.
 */

struct TtyRing {
    int capacity;
    unsigned int count;
    unsigned char *read_position;
    unsigned char *write_position;
    unsigned char bytes[0x100];
};

void func_01ED1D00(struct TtyRing *ring)
{
    ++ring->count;
    ++ring->write_position;
    if (ring->write_position == ring->bytes + ring->capacity)
        ring->write_position = ring->bytes;
}
