/* USA SCUS_976.15, 0x01E7B758, 92-byte body.
 * Resets the particle pool with 0x8C-byte records. The boot body shares the
 * accepted LEVEL_01_097FB8 implementation's measured stride and links.
 * Measured 13 December 2026: linked_exact (0 different words) at body level.
 * The span is interior to PAR_UpdateAndTesselate__F10DRAW_LayerT0Uib
 * [0x01E7B188,0x01E7BDF0): no global-function extent, so it is not an
 * independent placement candidate. No promotion credit.
 */
struct ParticleRecord8C {
    unsigned char fields[0x84];
    struct ParticleRecord8C *next_free;
    unsigned char tail[4];
};

struct ParticlePool8C {
    struct ParticleRecord8C *free_head;
    void *active_head;
    void **active_tail;
    struct ParticleRecord8C *records;
    int count;
};

typedef char ParticleRecord8CSizeCheck[sizeof(struct ParticleRecord8C) == 0x8C ? 1 : -1];

void func_01E7B758(struct ParticlePool8C *pool)
{
    struct ParticleRecord8C *record = pool->records;
    struct ParticleRecord8C *last = &record[pool->count - 1];

    while (record != last) {
        record->next_free = record + 1;
        ++record;
    }
    record->next_free = 0;
    pool->active_head = &pool->active_head;
    pool->active_tail = &pool->active_head;
    pool->free_head = pool->records;
}
