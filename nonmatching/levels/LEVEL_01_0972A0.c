/* USA LEVEL_01:0x0972A0. Reserve records in a particle group. */
typedef struct ParticlePage ParticlePage;

struct ParticlePage {
    ParticlePage *back;
    ParticlePage *next;
    char *records;
    unsigned short retired;
    unsigned short used;
};

typedef struct {
    unsigned int unknown;
    ParticlePage sentinel;
} ParticlePool;

typedef struct {
    ParticlePage *page;
    char pad04[0xE];
    unsigned char storage;
    unsigned char capacity_minus_one;
} ParticleGroup;

typedef struct {
    char pad00[8];
    unsigned short record_size;
} ParticleFormat;

extern ParticlePage *D_00298290;
extern ParticlePool D_0029829C;
extern ParticlePool D_002982B0;
extern ParticlePage *func_098108(ParticlePool *);
extern ParticlePage *func_0982A0(ParticlePool *);

char *func_0972A0(int *count, ParticleGroup *group, const ParticleFormat *format, int requested)
{
    int capacity = group->capacity_minus_one + 1;
    unsigned int storage = group->storage;
    ParticlePage *page = group->page;
    int stride = format->record_size;
    int offset, available;
    int can_allocate;

    if (page == (ParticlePage *)group || page->retired + page->used == capacity) {
        switch (storage) {
        case 0:
            can_allocate = D_00298290 != 0;
            break;
        case 1:
            can_allocate = D_0029829C.sentinel.next != &D_0029829C.sentinel ||
                           D_00298290 != 0;
            break;
        case 2:
            can_allocate = D_002982B0.sentinel.next != &D_002982B0.sentinel ||
                           D_0029829C.sentinel.next != &D_0029829C.sentinel ||
                           D_00298290 != 0;
            break;
        default:
            can_allocate = 0;
            break;
        }
        if (!can_allocate) {
            *count = 0;
            return 0;
        }

        page = group->page;
        {
            ParticlePage *fresh;

            if (storage == 0) {
                fresh = D_00298290;
                D_00298290 = fresh->next;
            } else if (storage == 1) {
                fresh = func_098108(&D_0029829C);
            } else {
                fresh = func_0982A0(&D_002982B0);
            }
            fresh->back = page;
            fresh->next = page->next;
            page->next->back = fresh;
            page->next = fresh;
            fresh->retired = 0;
            fresh->used = 0;
            page = fresh;
        }
    }

    offset = page->retired + page->used;
    available = capacity - offset;
    if (requested >= available)
        requested = available;
    page->used += requested;
    *count = requested;
    return page->records + offset * stride;
}

/*
 * USA LEVEL_01, pinned GCC -O2 -G0 and GNU EE assembler.
 * Isolated link emitted 412 of 516 retail bytes.
 * First differing word at +0x28 (free-list address setup).
 * Compare the two allocation-mode paths with the list owner and recover the two field-width decisions.
 */
