/* USA LEVEL_15.REL [0x0F8150, 0x0F83CC).
 * Isolated link with gnu-ee-trial-divpad-blockmove (-quiet -O2 -G0), gnu-ee-trial and SN ld.
 * LEVEL_15, LEVEL_21: 636/636 linked bytes, 128 differing words,
 * first differing word +0x8.
 *
 * Retry: Compare the compiler's 72-byte copy tail and the active-list head lifetime.
 */

typedef struct Node Node;
typedef struct Batch Batch;

struct Node {
    char pad00[0x18];
    void *instance;
    char pad1C[0xB0];
    void *model;
    char padD0[0x44];
    unsigned int count;
    Node *next;
};

typedef struct {
    char pad00[0x24];
    float position[3];
    float velocity[3];
    float age;
    float inverseLifetime;
    Node *node;
} Particle;

struct Batch {
    Batch *next;
    char pad04[8];
    Particle *particles;
    int count;
};

typedef struct {
    char pad00[8];
    Batch *batches;
    char pad0C[0x30];
    char nodePool[8];
    Node *active;
} Emitter;

extern void func_0F8130(char *particle);
extern void func_13BA10(int pool, int *slot);
extern void func_13B2B8(void *node);

void func_0F8150(Emitter *emitter)
{
    const float step = 0.033333335f;
    Batch *batch;
    Node *node;

    for (node = emitter->active; node != 0; node = node->next)
        node->count = 0;
    emitter->active = 0;

    for (batch = emitter->batches; batch != 0; batch = batch->next) {
        Particle *particle = batch->particles;
        Particle *end = particle + batch->count;

        do {
            if (1.0f < particle->age * particle->inverseLifetime) {
                --end;
                func_0F8130((char *)particle);
                if (particle != end)
                    *particle = *end;
            } else {
                particle->age += step;
                particle->position[0] += particle->velocity[0] * step;
                particle->position[1] += particle->velocity[1] * step;
                particle->position[2] += particle->velocity[2] * step;
                node = particle->node;
                if (node->model != 0 && node->instance == 0) {
                    func_13BA10((int)emitter->nodePool, (int *)&particle->node);
                    node = particle->node;
                }
                if (node->count == 0) {
                    node->count = 1;
                    node->next = emitter->active;
                    emitter->active = node;
                } else {
                    ++node->count;
                }
                ++particle;
            }
        } while (particle != end);
        batch->count = end - batch->particles;
    }
    for (node = emitter->active; node != 0; node = node->next)
        func_13B2B8(node);
}
