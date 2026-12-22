/* RAC5 role
 * Symbol: func_0A0CF8
 * Name: TakeStreamElements
 * Kind: descriptive
 * Subsystem: Memory / Chunked streams
 * Confidence: high
 * Behavior: Returns the address of the next free elements in the first open
 *   chunk of a stream and stores through the first argument how many were
 *   granted, at most the requested count. When no chunk is open it takes one
 *   from the shared pool, computes its capacity and links it; if the pool is
 *   empty it stores 0 and returns 0. A chunk whose capacity is used up is
 *   unlinked from the open list and the running total of the stream is
 *   increased.
 * Evidence: The free list and chunk size come from the pool record
 *   D_002A5A50, func_0A0950 links the stream into the registration list on
 *   first use, and the granted address is chunk data plus header plus element
 *   size times the used count. The type record supplies optional callbacks for
 *   a new chunk and for a custom take.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x0A0CF8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x0A0CF8 */
struct Stream;
struct Chunk;

struct Link {
    struct Link *prev;
    struct Link *next;
};

struct StreamType {
    int header_bytes;
    int element_bytes;
    void (*on_new_chunk)(struct Stream *, struct Chunk *);
    int (*take)(struct Stream *, struct Chunk *, int);
};

struct Chunk {
    struct Chunk *next;
    struct Link open_link;
    int data;
    int used;
    int capacity;
    struct Stream *owner;
};

struct Stream {
    struct Link registered;
    struct Chunk *chunks;
    struct Link open;
    struct StreamType *type;
    int total;
};

struct ChunkPool {
    int unk_00;
    struct Chunk *free;
    char pad_08[0x08];
    int chunk_bytes;
};

extern struct ChunkPool D_002A5A50;

void func_0A0950(struct Link *node);

static __inline__ int ListEmpty(struct Link *head)
{
    return head->next == head;
}

static __inline__ void ListInsert(struct Link *head, struct Link *link)
{
    struct Link *next = head->next;

    link->prev = head;
    link->next = next;
    next->prev = link;
    head->next = link;
}

static __inline__ void ListUnlink(struct Link *link)
{
    struct Link *prev = link->prev;
    struct Link *next = link->next;

    next->prev = prev;
    prev->next = next;
}

int func_0A0CF8(int *out_count, struct Stream *stream, int count)
{
    struct Link *head;
    struct StreamType *type;
    struct ChunkPool *pool;
    struct Chunk *fresh;
    struct Chunk *chunk;
    int start;
    int first;
    int left;
    int data;

    if (stream->registered.prev == 0) {
        func_0A0950(&stream->registered);
    }
    head = &stream->open;
    type = stream->type;
    if (ListEmpty(head)) {
        pool = &D_002A5A50;
        fresh = pool->free;
        if (fresh == 0) {
            *out_count = 0;
            return 0;
        }
        pool->free = fresh->next;
        fresh->next = stream->chunks;
        stream->chunks = fresh;
        chunk = fresh;
        chunk->owner = stream;
        chunk->used = 0;
        chunk->capacity = (pool->chunk_bytes - type->header_bytes) / type->element_bytes;
        if (type->on_new_chunk) {
            type->on_new_chunk(stream, chunk);
        }
        ListInsert(head, &chunk->open_link);
    } else {
        chunk = (struct Chunk *)((char *)head->next - 4);
    }
    start = chunk->used;
    first = start;
    left = chunk->capacity - chunk->used;
    if (left < count) {
        count = left;
    }
    if (type->take) {
        data = type->take(stream, chunk, count);
        count = chunk->used - start;
    } else {
        chunk->used = first + count;
        data = chunk->data + type->header_bytes + type->element_bytes * first;
    }
    if (chunk->used == chunk->capacity) {
        ListUnlink(&chunk->open_link);
    }
    stream->total += count;
    *out_count = count;
    return data;
}
