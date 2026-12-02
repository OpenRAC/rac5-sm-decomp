/*
 * 1428 of 1496 bytes, 354 differing words from +0x08 at the representative placement.
 * Reopen after verifying the mixed-bank matrix helper ABI and isolating the per-kind trajectory and camera branches.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    unsigned char reserved_00[0x30];
    Vec3 position;
    unsigned char reserved_3c[0x28];
    unsigned int flags;
} Actor;

typedef struct {
    float biasY;
    unsigned char reserved_04[0xc];
    float rotation;
    float alphaTime;
    float alphaScale;
    float travelTime;
} Settings;

typedef struct {
    float x, y;
    float stepX, stepY;
    Vec3 origin;
    Vec3 position;
    Vec3 velocity;
    Vec3 control;
} Particle;

typedef struct ParticleList {
    struct ParticleList *prev;
    struct ParticleList *next;
    Particle *particles;
    unsigned short start;
    unsigned short count;
    unsigned char reserved_10[4];
    int mode;
    Actor *source;
    unsigned int color;
    float time;
    float distance;
    float height;
    Actor *target;
    Settings *settings;
} ParticleList;

extern unsigned int func_1EB278(float value);
extern void func_001000(unsigned int camera);
extern char *func_0011D8(void);
extern void func_124208(float *dst, float *src, float *point, float rotation);
extern void func_0DEC30(Vec3 *out, Particle *particle, const Actor *camera,
                        const Actor *target, float distance);
extern void func_0DFF58(void *viewMask, void *color, void *position, float scale);

static __inline__ void step_pair(Particle *particle)
{
    float x = particle->x;
    float y = particle->y;

    particle->x = particle->stepY * x + particle->stepX * y;
    particle->y = particle->stepY * y - particle->stepX * x;
}

static __inline__ float quadratic(float start, float middle, float end,
                                 float left, float right, float time, float inverse)
{
    return start * left + ((middle + middle) * inverse) * time + end * right;
}

void func_0DF980(ParticleList *head)
{
    Settings *settings = head->settings;
    ParticleList *page = head->next;
    unsigned int viewMask = 0;
    unsigned int camera = 0;

    if (head->mode == 1) {
        if (head->time != 0.0f)
            head->time -= 1.0f;
    } else if (head->mode == 2) {
        if (head->time > 0.0f) {
            unsigned int alpha = func_1EB278(head->time / settings->alphaTime *
                                             settings->alphaScale);

            head->color = (alpha << 24) | (head->color & 0xffffffu);
            head->time -= 1.0f;
        }
    }

    do {
        Actor *view;
        Actor *target;

        func_001000(camera);
        view = (Actor *)func_0011D8();
        target = head->target;
        if (__builtin_fabsf(view->position.x - target->position.x) < 12.0f &&
            __builtin_fabsf(view->position.y - target->position.y) < 12.0f &&
            __builtin_fabsf(view->position.z - target->position.z) < 12.0f) {
            viewMask |= 1u << camera;
        }
        camera++;
    } while (camera == 0);

    for (; page != head; page = page->next) {
        Particle *first = page->particles + page->start;
        Particle *end = first + page->count;
        Particle *particle = first;

        do {
            switch (head->mode) {
            case 0:
                if (!head->target || (head->target->flags & 6u)) {
                    if (particle == first)
                        particle = ++first;
                    else
                        *particle = *--end;
                    continue;
                }
                step_pair(particle);
                particle->velocity.y -= settings->biasY;
                func_124208(&particle->velocity.x, &particle->velocity.x,
                            &particle->control.x, settings->rotation);
                particle->velocity.y += settings->biasY;
                particle->position = particle->velocity;
                if (viewMask) {
                    Vec3 point;

                    func_0DEC30(&point, particle, 0, head->target, head->distance);
                    func_0DFF58((void *)viewMask, (void *)head->color, &point, 0.5f);
                }
                break;

            case 1: {
                Vec3 control;
                Vec3 finish;
                float time = 1.0f - head->time / settings->travelTime;
                float inverse = 1.0f - time;
                float left = inverse * inverse;
                float right = time * time;

                control.x = (head->target->position.x - particle->origin.x) * 0.5f;
                control.y = (head->target->position.y - particle->origin.y) * 0.5f;
                control.z = (head->target->position.z - particle->origin.z) * 0.5f;
                control.x = (control.x + particle->origin.x) + particle->control.x;
                control.y = (control.y + particle->origin.y) + particle->control.y;
                control.z = (control.z + particle->origin.z) + particle->control.z;
                finish = head->source->position;
                finish.y += head->height;

                particle->position.x = quadratic(particle->origin.x, control.x, finish.x,
                                                 left, right, time, inverse);
                particle->position.y = quadratic(particle->origin.y, control.y, finish.y,
                                                 left, right, time, inverse);
                particle->position.z = quadratic(particle->origin.z, control.z, finish.z,
                                                 left, right, time, inverse);

                particle->velocity.x = particle->position.x - head->target->position.x;
                particle->velocity.y = particle->position.y - head->target->position.y;
                particle->velocity.z = particle->position.z - head->target->position.z;
                if (viewMask)
                    func_0DFF58((void *)viewMask, (void *)head->color, &particle->position, 1.0f);
                break;
            }

            case 2: {
                Actor *view;

                func_001000(0);
                view = (Actor *)func_0011D8();
                func_0DEC30(&particle->position, particle, view, head->target, head->distance);
                step_pair(particle);
                break;
            }
            }

            particle++;
        } while (particle != end);

        page->count = end - first;
        page->start = first - page->particles;
    }
}
