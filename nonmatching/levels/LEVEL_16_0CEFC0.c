/* USA LEVEL_16:0x0CEFC0. Runs the secondary callback for an effect list, with three update modes.
 * The pinned GNU EE profile at -O2 -G0 links 1336 of 1504 bytes across
 * the four measured placements, with 368 differing words from +0x0.
 * Reopen when the rotation helper's live float and the draw helper's
 * packed arguments have reviewed contracts.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float basis_x;
    float basis_y;
    float turn_sine;
    float turn_cosine;
    Vec3 start;
    Vec3 world;
    Vec3 local;
    Vec3 control;
} Element;

typedef struct {
    char pad00[0x30];
    Vec3 position;
    char pad3c[0x28];
    unsigned int flags;
} Actor;

typedef struct {
    float height;
    char pad04[0x0c];
    float rotation;
    float fade_duration;
    float fade_scale;
    float travel_duration;
} Settings;

typedef struct Effect Effect;

struct Effect {
    char pad00[4];
    Effect *next;
    Element *elements;
    unsigned short first;
    unsigned short count;
    char pad10[4];
    int mode;
    Actor *destination;
    unsigned int color;
    float timer;
    float travel;
    float height;
    Actor *owner;
    Settings *settings;
};

extern void func_000BF0(int view);
extern char *func_000DD0(void);
extern int func_196D18(float value);
extern void func_103A38(float *out, float *in, float *point, float rotation);
extern void func_0CE270(Vec3 *out, Element *entry, const char *camera,
                        Actor *owner, float travel);
extern void func_0CF5A0(unsigned int views, unsigned int color,
                        Vec3 *position, float scale);

static __inline__ void RotateBasis(Element *entry)
{
    float x = entry->basis_x;
    float y = entry->basis_y;

    entry->basis_x = entry->turn_cosine * x + entry->turn_sine * y;
    entry->basis_y = entry->turn_cosine * y - entry->turn_sine * x;
}

static __inline__ float Interpolate(float start, float owner, float control,
                                    float end, float t, float u)
{
    float middle = (owner - start) * 0.5f + start;
    float weighted;

    middle += control;
    weighted = ((middle + middle) * u) * t;
    return (start * (u * u) + weighted) + end * (t * t);
}

void func_0CEFC0(Effect *effect)
{
    Settings *settings = effect->settings;
    Effect *child = effect->next;
    unsigned int views = 0;
    unsigned int view;

    if (effect->mode == 1 && effect->timer != 0.0f) {
        effect->timer -= 1.0f;
    } else if (effect->mode == 2 && 0.0f < effect->timer) {
        unsigned int alpha = func_196D18((effect->timer / settings->fade_duration)
                                       * settings->fade_scale);

        effect->color = (alpha << 24) | (effect->color & 0xffffffu);
        effect->timer -= 1.0f;
    }

    for (view = 0; view < 2; ++view) {
        const Vec3 *camera;
        const Vec3 *owner;

        func_000BF0(view);
        camera = (const Vec3 *)(func_000DD0() + 0x30);
        owner = &effect->owner->position;
        if (!(__builtin_fabsf(camera->x - owner->x) < 12.0f)
            && !(__builtin_fabsf(camera->y - owner->y) < 12.0f)
            && !(__builtin_fabsf(camera->z - owner->z) < 12.0f)) {
            views |= 1u << view;
        }
    }

    for (; child != effect; child = child->next) {
        Element *first = child->elements + child->first;
        Element *end = first + child->count;
        Element *entry = first;

        do {
            if (effect->mode == 0) {
                if (!effect->owner || (effect->owner->flags & 6u)) {
                    if (entry == first) {
                        ++first;
                        entry = first;
                    } else {
                        *entry = *--end;
                    }
                    continue;
                }

                RotateBasis(entry);
                entry->local.y -= settings->height;
                func_103A38(&entry->local.x, &entry->local.x, &entry->control.x,
                            settings->rotation);
                entry->local.y += settings->height;
                entry->world = entry->local;
                if (views) {
                    Vec3 point;

                    func_0CE270(&point, entry, 0, effect->owner, effect->travel);
                    func_0CF5A0(views, effect->color, &point, 0.5f);
                }
            } else if (effect->mode == 1) {
                const Vec3 *owner = &effect->owner->position;
                const Vec3 *destination = &effect->destination->position;
                float t = 1.0f - effect->timer / settings->travel_duration;
                float u = 1.0f - t;

                entry->world.x = Interpolate(entry->start.x, owner->x,
                                            entry->control.x, destination->x, t, u);
                entry->world.y = Interpolate(entry->start.y, owner->y,
                                            entry->control.y,
                                            destination->y + effect->height, t, u);
                entry->world.z = Interpolate(entry->start.z, owner->z,
                                            entry->control.z, destination->z, t, u);
                owner = &effect->owner->position;
                entry->local.x = entry->world.x - owner->x;
                entry->local.y = entry->world.y - owner->y;
                entry->local.z = entry->world.z - owner->z;
                if (views)
                    func_0CF5A0(views, effect->color, &entry->world, 1.0f);
            } else if (effect->mode == 2) {
                const char *camera;

                func_000BF0(0);
                camera = func_000DD0();
                func_0CE270(&entry->world, entry, camera, effect->owner,
                            effect->travel);
                RotateBasis(entry);
            }
            ++entry;
        } while (entry != end);

        child->count = end - first;
        child->first = first - child->elements;
    }
}
