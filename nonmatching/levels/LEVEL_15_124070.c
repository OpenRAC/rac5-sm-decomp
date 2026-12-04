/* USA LEVEL_15.REL at 0x124070. 792 of 812 bytes linked. The first differing
 * word is +0x8 at both placements. Recover hit result and sound list storage
 * lifetimes across both contact paths.
 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Surface Surface;
typedef struct Candidate Candidate;
typedef struct SoundVoice SoundVoice;
typedef struct SoundObject SoundObject;

typedef struct SurfaceMethods {
    void *reserved_00;
    void (*describe)(Vec3 *, Surface *);
} SurfaceMethods;

struct Surface {
    const SurfaceMethods *methods;
};

typedef struct Step {
    char reserved_00[8];
    float radius;
    char reserved_0c[0x14];
    float elapsed;
    char reserved_24[0xC];
    float limit;
    float scale;
} Step;

typedef struct Particle {
    float remaining;
    Vec3 position;
    Vec3 velocity;
    const Step *step;
} Particle;

typedef struct Group {
    unsigned int reserved_00;
    struct Group *next;
    Particle *storage;
    unsigned short first, count;
} Group;

typedef struct SoundList {
    void *descriptor;
    void *next, *prev;
    int count;
} SoundList;

typedef struct SoundParams {
    char reserved_00[8];
    float f08;
    float f0c;
    float f10;
    char reserved_14[0x14];
    float f28;
} SoundParams;

typedef struct ContactLists {
    char reserved_00[0x17C];
    Candidate **candidates;
} ContactLists;

typedef struct Reference {
    char reserved_00[0x30];
    Vec3 position;
} Reference;

typedef struct SoundState {
    char reserved_00[0xA0];
    SoundList list;
    float distance_limit;
} SoundState;

extern SoundParams D_0015D728;
extern char D_00170C28[];
extern ContactLists D_002F3D20;
extern Reference D_00177D78;
extern SoundState D_002F2FE0;

extern int func_133658(const Vec3 *origin, const Vec3 *delta, unsigned int mask,
                       unsigned int flags, float limit, float radius);
extern Surface *func_133BA8(float *fraction, Vec3 *point, Vec3 *normal,
                            const Vec3 *origin, const Vec3 *delta,
                            const void *context, Candidate **candidates, int count,
                            float limit, float radius);
extern void func_115318(int index, Vec3 *point, const Vec3 *description, const Vec3 *normal);
extern SoundVoice *func_12B2C0(int index, SoundList *obj, Vec3 *position, SoundVoice **out,
                               float first, float second, float third, float fourth);

void func_124070(Group *head)
{
    Group *group;

    for (group = head->next; group != head; group = group->next) {
        Particle *first = group->storage + group->first;
        Particle *end = first + group->count;
        Particle *particle = first;

        do {
            float remaining = particle->remaining;

            if (remaining <= 0.0f) {
                --end;
                *particle = *end;
            } else {
                const Step *step = particle->step;
                Vec3 origin, delta, point, normal, description;
                float fraction;
                float limit, radius;
                int count;
                Surface *surface = 0;

                particle->remaining = remaining - step->elapsed;
                origin.x = particle->position.x + particle->velocity.x * remaining;
                origin.y = particle->position.y + particle->velocity.y * remaining;
                origin.z = particle->position.z + particle->velocity.z * remaining;
                delta.x = step->scale * particle->velocity.x;
                delta.y = step->scale * particle->velocity.y;
                delta.z = step->scale * particle->velocity.z;
                limit = step->limit;
                radius = step->radius;

                count = func_133658(&origin, &delta, 0, 0, limit, radius);
                if (count != 0)
                    surface = func_133BA8(&fraction, &point, &normal, &origin, &delta,
                                           D_00170C28, D_002F3D20.candidates, count, limit, radius);

                if (surface != 0) {
                    float dx, dy, dz, distance;

                    surface->methods->describe(&description, surface);
                    func_115318(0, &point, &description, &normal);
                    dx = D_00177D78.position.x - point.x;
                    dy = D_00177D78.position.y - point.y;
                    dz = D_00177D78.position.z - point.z;
                    distance = (dx * dx + dy * dy) + dz * dz;
                    if (!(D_002F2FE0.distance_limit < distance))
                        func_12B2C0(8, &D_002F2FE0.list, &point, 0,
                                    D_0015D728.f0c, D_0015D728.f10,
                                    D_0015D728.f28, D_0015D728.f08);
                    --end;
                    *particle = *end;
                } else {
                    ++particle;
                }
            }
        } while (particle != end);

        group->count = end - (group->storage + group->first);
    }
}
