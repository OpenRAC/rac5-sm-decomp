/* Consume one byte from the TTY receive ring and wrap its cursor. */
struct TtyRing {
    int capacity;
    unsigned int count;
    unsigned char *read_position;
    unsigned char *write_position;
    unsigned char bytes[0x100];
};

void func_01ED1D40(struct TtyRing *ring)
{
    --ring->count;
    ++ring->read_position;
    if (ring->read_position == ring->bytes + ring->capacity)
        ring->read_position = ring->bytes;
}
