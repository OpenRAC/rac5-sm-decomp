/* RAC5 role
 * Symbol: func_02AA60
 * Name: QueueModelPackets
 * Kind: inferred
 * Subsystem: Models / Draw queue
 * Confidence: medium
 * Behavior: Appends one 24-byte packet per source entry to one of two queues
 *   of 128 packets. The number of entries is cut to the free room, and nothing
 *   happens when the queue is full. Each packet gets its own index, a layer, a
 *   pass, the state bits of the unit it refers to, two words of the caller,
 *   two words of the source entry and the address of the unit; the count of
 *   the queue is updated at the end.
 * Evidence: D_0017B278 holds two arrays of 128 packets followed by two
 *   counts, and the packet index and room are computed from them. The caller
 *   LEVEL_01_035788 calls it for the two part lists of a model. The meaning of
 *   the ninth argument, which is not read, and of the copied words is not
 *   known.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x02AA60, LEVEL_21.REL + 0x02AA60; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x02AA60 */
typedef struct Unit {
    char pad00[0x84];
    unsigned short flags;
    char pad86[0xF8 - 0x86];
} Unit;

typedef struct Source {
    char pad00[2];
    unsigned char unit;
    char pad03;
    unsigned int w4;
    unsigned int w8;
} Source;

typedef struct Packet {
    unsigned int index : 13;
    unsigned int layer : 5;
    unsigned int pass : 3;
    unsigned int state : 10;
    unsigned int done : 1;
    unsigned int w04;
    unsigned int w08;
    unsigned int w0C;
    unsigned int w10;
    Unit *unit;
} Packet;

typedef struct Queue {
    Packet packets[2][128];
    char pad1800[0x200];
    int count[2];
} Queue;

extern Queue D_0017B278;

static __inline__ void FillPacket(Packet *packet, unsigned int index, unsigned int layer, unsigned int pass, Unit *unit,
                                  unsigned int a, unsigned int b, Source *source)
{
    unsigned int state = unit->flags;

    packet->w0C = source->w8;
    packet->w04 = a;
    packet->w08 = b;
    packet->unit = unit;
    packet->index = index;
    packet->layer = layer;
    packet->state = state;
    packet->pass = pass;
    packet->done = 0;
    packet->w10 = source->w4;
}

void func_02AA60(int queue, Source *source, int count, unsigned int a, unsigned int b, unsigned int layer, Unit *units, unsigned int pass,
                 int unread)
{
    Packet *base = D_0017B278.packets[queue];
    Packet *packet = base + D_0017B278.count[queue];
    int room = 128 - (packet - base);
    Source *current;
    Source *end;

    if (room < count) {
        if (room == 0)
            return;
        count = room;
    }
    current = source;
    end = current + count;
    do {
        FillPacket(packet, packet - base, layer, pass, &units[current->unit], a, b, current);
        current++;
        packet++;
    } while (current != end);
    D_0017B278.count[queue] = packet - base;
}
