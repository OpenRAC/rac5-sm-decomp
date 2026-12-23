/* RAC5 role
 * Symbol: func_102F58
 * Name: UpdateRisingParticles
 * Kind: descriptive
 * Subsystem: Particles / Unit blocks
 * Confidence: high
 * Behavior: Per-step update of one kind of particle. For each group of a
 *   circular list it walks the live entries: an entry whose age reached 1 is
 *   dropped, either by moving the start of the group or by copying the last
 *   entry over it. The others grow older by their rate, and once their delay
 *   is over the age starts again from zero, the sideways speed is damped and
 *   the entry rises during the first third of its life and falls afterwards.
 *   The new start and count are stored in the group. Returns nothing.
 * Evidence: The function at LEVEL_01:0x103DD0 passes this address as the
 *   update callback together with the entry size 72 when it creates the
 *   particle type through the function at LEVEL_01:0x096948. The names rise
 *   and fall describe the sign of the two values added to the vertical speed.
 *   The other fields of an entry are not established.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x102F58, LEVEL_02.REL + 0x109108,
 *   LEVEL_03.REL + 0x1017F0 and 9 more placements of this source; 12 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x102F58 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    int w00;
    Vec3 position;
    Vec3 velocity;
    float age;
    float rate;
    char pad24[0xC];
    float fall;
    float w34;
    float drag;
    float delay;
    int w40;
    float rise;
} Particle;

typedef struct Group {
    char pad00[4];
    struct Group *next;
    Particle *items;
    unsigned short first;
    unsigned short count;
} Group;

static inline void Add(Vec3 *v, const Vec3 *d)
{
    v->x += d->x;
    v->y += d->y;
    v->z += d->z;
}

static inline void Slow(Vec3 *v, float drag)
{
    v->x *= drag;
    v->z *= drag;
}

static inline void Step(float *v, float d, float max)
{
    *v += d;
    if (*v > max)
        *v = max;
}

static inline void Move(Particle *p, Vec3 *velocity)
{
    Slow(velocity, p->drag);
    if (p->age <= 0.33f)
        velocity->y += p->rise;
    else
        velocity->y -= p->fall;
    Add(&p->position, velocity);
}

static inline void Update(Particle *p)
{
    Step(&p->age, p->rate, 1.0f);
    if (!(p->age < p->delay)) {
        if (p->delay > 0.0f) {
            p->delay = -1.0f;
            p->age = 0.0f;
        }
        Move(p, &p->velocity);
    }
}

void func_102F58(Group *list)
{
    Group *group;

    for (group = list->next; group != list; group = group->next) {
        float full = 1.0f;
        Particle *first = group->items + group->first;
        Particle *last = first + group->count;
        Particle *p = first;

        do {
            if (p->age >= full) {
                if (p == first) {
                    first++;
                } else {
                    last--;
                    *p = *last;
                    continue;
                }
            } else {
                Update(p);
            }
            p++;
        } while (p != last);
        group->count = last - first;
        group->first = first - group->items;
    }
}
