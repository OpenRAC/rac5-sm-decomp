/* Emits a ribbon endpoint, splitting the ribbon at the previous endpoint when
 * a fresh segment is required. The first allocation can succeed on its own.
 */
typedef struct {
    float x;
    float y;
    float z;
} RibbonVector;

typedef struct {
    float age;
    RibbonVector position;
    RibbonVector direction;
    float width;
    float expiry;
} RibbonParticle;

typedef struct RibbonBlock RibbonBlock;

struct RibbonBlock {
    RibbonBlock *next;
    RibbonBlock *previous;
    RibbonParticle *particles;
    unsigned short start;
    unsigned short count;
};

typedef struct {
    char pad0[0x14];
    float duration;
} RibbonSettings;

struct RibbonGroup {
    RibbonBlock *first;
    RibbonBlock *last;
    struct RibbonGroup *activeNext;
    struct RibbonGroup *activePrevious;
    unsigned short groupIndex;
    unsigned short count;
    RibbonSettings *settings;
};

typedef struct {
    RibbonVector position;
    RibbonVector direction;
    float width;
    float time;
} RibbonEndpoint;

extern const RibbonVector D_001752F8;
struct N0973E8;
extern char *PAR_Emit__FPiP9PAR_Groupi(char *count, struct N0973E8 *group,
                                     int requested) __asm__("func_088350");

static __inline__ RibbonParticle *Emit(struct RibbonGroup *group, int *count)
{
    return (RibbonParticle *)PAR_Emit__FPiP9PAR_Groupi((char *)count,
                                                    (struct N0973E8 *)group, 1);
}

static __inline__ void WriteBreak(RibbonParticle *particle, float age,
                                  const RibbonVector *position)
{
    particle->age = age;
    particle->position.x = position->x;
    particle->position.y = position->y;
    particle->position.z = position->z;
    particle->direction.x = D_001752F8.x;
    particle->direction.y = D_001752F8.y;
    particle->direction.z = D_001752F8.z;
    particle->expiry = 0.0f;
    particle->width = 0.0f;
}

static __inline__ RibbonParticle *Previous(struct RibbonGroup *group,
                                           RibbonBlock *block)
{
    RibbonBlock *sentinel = (RibbonBlock *)group;
    int index = 1;
    int fromEnd;

    while (block != sentinel) {
        fromEnd = block->count - (index + 1);
        if (fromEnd >= 0)
            return &block->particles[block->start + fromEnd];
        index -= block->count;
        block = block->next;
    }
    return 0;
}

static __inline__ void WriteEndpoint(RibbonParticle *particle,
                                     const RibbonEndpoint *endpoint,
                                     const RibbonSettings *settings)
{
    particle->age = 1.0f;
    particle->position.x = endpoint->position.x;
    particle->position.y = endpoint->position.y;
    particle->position.z = endpoint->position.z;
    particle->direction.x = endpoint->direction.x;
    particle->direction.y = endpoint->direction.y;
    particle->direction.z = endpoint->direction.z;
    particle->width = endpoint->width;
    particle->expiry = endpoint->time + settings->duration;
}

void func_0D4810(struct RibbonGroup *group, const RibbonEndpoint *endpoint,
                 int split, float minimumDistanceSquared)
{
    RibbonBlock *first;
    RibbonParticle *particle;
    RibbonVector previous;
    float age;
    int count;

    if (split) {
        if (group->last != (RibbonBlock *)group) {
            first = group->first;
            particle = &first->particles[first->start + first->count - 1];
            age = particle->age;
            previous = particle->position;
            particle = Emit(group, &count);
            if (count == 0)
                return;
            WriteBreak(particle, age, &previous);
            particle = Emit(group, &count);
            if (count == 0)
                return;
            WriteBreak(particle, 1.0f, &endpoint->position);
        }
        particle = Emit(group, &count);
    } else {
        first = group->first;
        particle = Previous(group, first);
        if (particle != 0) {
            float x = endpoint->position.x - particle->position.x;
            float y = endpoint->position.y - particle->position.y;
            float z = endpoint->position.z - particle->position.z;

            if (minimumDistanceSquared <= x * x + y * y + z * z) {
                particle = &first->particles[first->start + first->count - 1];
                WriteEndpoint(particle, endpoint, group->settings);
                return;
            }
        }
        particle = Emit(group, &count);
    }

    if (count != 0)
        WriteEndpoint(particle, endpoint, group->settings);
}

/* Pinned GNU EE yields 752 of 1084 bytes and first differs at +0x0.
 * Revisit the separate allocation-result lifetimes and the original
 * split and ordinary append paths, including partial allocation failure.
 */
