/* USA LEVEL_22:0x1161A8. Tests the four riders against the object plane
 * and updates two timers. The selected rider can trigger a sound.
 */
typedef struct { float x, y, z; } Vec3;
typedef struct Obj Obj;
typedef struct Voice Voice;
typedef struct { char pad00[0xd]; unsigned char retry; } Config;
typedef struct {
    char pad00[0x70];
    Obj *neighbor;
    char pad74[0x18];
    float radius, retry, active;
    char pad98[8];
    float distance;
} State;
struct Obj {
    char pad00[0x20];
    Vec3 normal;
    char pad2c[4];
    Vec3 position;
    char pad3c[0x18];
    Config *config;
    State *state;
};
typedef struct { char pad00[0x14]; float a, b, c, d; } Sound;
typedef struct { char pad00[0x118]; Sound *sound; } SoundBank;

extern Obj D_00186D40;
extern int D_001668A4;
extern SoundBank D_002E7880;
extern int func_1311A0(void *);
extern int func_1311E0(int, unsigned int);
extern int func_057DD8(void);
extern void func_055508(void *);
extern void func_0733A8(Obj *, int, Voice **, int, int, int, unsigned char, int,
                       float, float, float, float);

static __inline__ float Norm(const Vec3 *a)
{
    return __builtin_sqrtf(a->x * a->x + a->y * a->y + a->z * a->z);
}

void func_1161A8(Obj *obj)
{
    Config *config;
    State *state;
    Vec3 delta;
    int index, selected;

    if (!obj)
        return;
    config = obj->config;
    state = obj->state;
    if (!config || !state)
        return;
    delta.x = D_00186D40.position.x - obj->position.x;
    delta.y = D_00186D40.position.y - obj->position.y;
    delta.z = D_00186D40.position.z - obj->position.z;
    state->distance = Norm(&delta);
    if (state->retry > 0.0f) {
        state->retry -= 1.0f;
        if (state->retry > 0.0f)
            return;
        state->retry = 0.0f;
    }
    if (!D_001668A4)
        return;

    selected = func_1311A0((void *)D_001668A4);
    for (index = 0; index < 4; ++index) {
        Obj *rider = (Obj *)func_1311E0(D_001668A4, (unsigned char)index);
        if (rider) {
            Vec3 along, cross;
            Vec3 *n = &obj->normal;
            float s, distance;
            delta.x = rider->position.x - obj->position.x;
            delta.y = rider->position.y - obj->position.y;
            delta.z = rider->position.z - obj->position.z;
            if (index == selected)
                delta.y += 0.75f;
            s = (n->x * delta.x + n->y * delta.y + n->z * delta.z) /
                (n->x * n->x + n->y * n->y + n->z * n->z);
            along.x = s * n->x;
            along.y = s * n->y;
            along.z = s * n->z;
            cross.x = delta.x - along.x;
            cross.y = delta.y - along.y;
            cross.z = delta.z - along.z;
            if (Norm(&along) <= 0.5f && (distance = Norm(&cross)) <= state->radius * 10.0f) {
                if (!state->neighbor || !state->neighbor->state ||
                        state->neighbor->state->radius * 4.0f <= distance) {
                    if (func_057DD8() && index == selected) {
                        Sound *sound;
                        func_055508(obj);
                        sound = D_002E7880.sound;
                        if (sound)
                            func_0733A8(obj, (int)sound, 0, 0, 0, 0, 0, 1,
                                        sound->a, sound->b, sound->c, sound->d);
                    }
                    state->active = 180.0f;
                } else if (config->retry && state->retry <= 0.0f) {
                    state->retry = 15.0f;
                }
            }
        }
    }
}

/* Local comparison with gnu-ee-trial-divpad.
 * LEVEL_22 944/988 bytes, 236 differing words, first at +0x0.
 * LEVEL_23 944/988 bytes, 236 differing words, first at +0x0.
 * Reopening condition
 * Trace A0 at the rider helper and recover the lifetime of the sound fields
 * across the stop/restart branch.
 */
