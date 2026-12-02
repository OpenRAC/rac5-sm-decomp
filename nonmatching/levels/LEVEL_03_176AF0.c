/* USA LEVEL_03.REL:0x176AF0. Compacts animation pools and renormalizes
 * one orientation per update.
 * GNU EE divpad emits 608 of 604 bytes and first differs at +0x4C.
 * Reopen with a measured compiler form for the 68-byte aggregate copy and aligned/unaligned paths.
 */
typedef struct Element Element;

typedef struct {
    char unknown[8];
    Element *element;
} EntityState;

typedef struct {
    char unknown_00[0x58];
    EntityState *state;
} Entity;

struct Element {
    char unknown_00[0x34];
    Entity *entity;
    float x;
    float y;
    char unknown_40[4];
};

typedef struct Pool {
    struct Pool *next;
    char unknown_04[8];
    Element *elements;
    int count;
} Pool;

typedef struct {
    char unknown[8];
    Pool *first;
} PoolList;

extern int D_002200DC;
extern float D_003B0D38;
extern float D_003B0D3C;
extern float sqrtf(float value);

void func_176AF0(PoolList *list)
{
    Pool *pool;
    int cursor = D_002200DC;
    const float sine = D_003B0D38;
    const float cosine = D_003B0D3C;
    int total = 0;

    for (pool = list->first; pool != 0; pool = pool->next) {
        Element *element = pool->elements;
        Element *end = element + pool->count;
        int remaining;

        do {
            if (element->entity != 0) {
                float x = element->x;
                float y = element->y;

                element->y = cosine * y + sine * x;
                element->x = cosine * x - sine * y;
                element++;
            } else {
                --end;
                *element = *end;
                if (end->entity != 0) {
                    end->entity->state->element = element;
                }
            }
        } while (element != end);

        remaining = end - pool->elements;
        pool->count = remaining;
        if (cursor < remaining) {
            Element *selected = &pool->elements[cursor];
            float inverse_length = 1.0f / sqrtf(selected->x * selected->x + selected->y * selected->y);

            selected->x *= inverse_length;
            selected->y *= inverse_length;
            cursor += 0xFFFF;
        }
        cursor -= remaining;
        total += remaining;
    }
    if (++D_002200DC >= total) {
        D_002200DC = 0;
    }
}
