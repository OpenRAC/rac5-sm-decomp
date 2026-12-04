/*
 * USA LEVEL_01:0x091928, 464 bytes. Updates batches of 0x70-byte particles.
 * The GNU EE blockmove route reproduces the complete body at twenty USA
 * placements when the active-particle slot is bound locally.
 * Full-program qualification and shared particle declarations await review.
 */
typedef struct Particle {
    void (*update)(struct Particle *);
    unsigned char payload[0x6C];
} Particle;

typedef struct PAR_Group {
    struct PAR_Group *previous;
    struct PAR_Group *next;
    /* A list head has outer links. Its batch entries use these same bytes for records. */
    union {
        struct {
            struct PAR_Group *outer_next;
            struct PAR_Group *outer_previous;
        } head;
        struct {
            struct Particle *records;
            unsigned short first;
            unsigned short count;
        } batch;
    } links;
} PAR_Group;

struct ActiveParticle {
    void *record;
};

extern struct ActiveParticle D_001F6398;

void func_091928(PAR_Group *head)
{
    PAR_Group *batch;

    for (batch = head->next; batch != head; batch = batch->next) {
        Particle *first = batch->links.batch.records + batch->links.batch.first;
        Particle *end = first + batch->links.batch.count;
        Particle *current = first;

        /* The original loop tests the end pointer after processing a slot. */
        do {
            if (current->update != 0) {
                D_001F6398.record = current;
                ((Particle *)D_001F6398.record)->update(current);
                if (D_001F6398.record == 0) {
                    if (current == first) {
                        ++first;
                        current = first;
                    } else {
                        --end;
                        *current = *end;
                    }
                    continue;
                }
            }
            ++current;
        } while (current != end);

        batch->links.batch.count = end - first;
        batch->links.batch.first = first - batch->links.batch.records;
    }
    D_001F6398.record = 0;
}
