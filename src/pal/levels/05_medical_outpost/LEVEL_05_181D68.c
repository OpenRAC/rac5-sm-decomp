/* RAC5 role
 * Symbol: func_181D68
 * Name: UpdateBossBombCloud
 * Kind: inferred
 * Subsystem: Boss / Bomb
 * Confidence: medium
 * Behavior: Frame update of a bomb with 150 particles. State 1 shrinks the
 *   landing marker under the hero while the owner's animation runs. State 2
 *   moves the bomb along its arc, lets one more particle fall behind each
 *   frame and marks the landing point; at the end it plays the impact sound.
 *   States 3 and 4 let the particles wander or spread for a while and test
 *   them for hits, state 5 shrinks them and frees the object. State 6 is a
 *   cloud that drives forward, speeds up and restarts up to five particles per
 *   frame.
 * Evidence: The class table names this function Lvl05MBBomb::update; what MB
 *   stands for is not known. The arc is evaluated with the gravity D_00210F50,
 *   the 150 particles of a bomb are one row of D_00383788. func_1839D0 draws
 *   one particle, func_184320 pulses it, func_1843E0, func_184608 and
 *   func_184500 test it for a hit.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x1831C0
 */

/* LEVEL_05.REL:0x1831C0 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 side;
    Vec3 up;
    Vec3 heading;
    Vec3 position;
    Vec3 wander;
    float timer;
    float blend;
    unsigned char rising;
} Particle;

typedef struct {
    char pad00[8];
    float rate;
} Animation;

typedef struct {
    char pad00[0x48];
    Animation *animation;
} Owner;

typedef struct {
    char data[0x28];
} Marker;

typedef struct {
    int words[2];
} Path;

typedef struct {
    Vec3 start;
    Vec3 velocity;
    float duration;
    Marker marker;
    Path path;
    Owner *owner;
    float size;
    int word_54;
    unsigned char slot;
    unsigned char count;
} Bomb;

typedef struct {
    Vec3 right;
    float pad0C;
    Vec3 up;
    float pad1C;
    Vec3 forward;
    float pad2C;
    Vec3 position;
    char pad3C[0x45 - 0x3C];
    unsigned char state;
    unsigned char step;
    char pad47[0x58 - 0x47];
    Bomb *bomb;
    char pad5C[0x70 - 0x5C];
    float timer;
} Object;

typedef struct {
    char pad00[0x14];
    float volume;
    float pitch;
    float near;
    float far;
} Sound;

typedef struct {
    char pad00[8];
    float width;
    float height;
} MarkerSize;

extern MarkerSize D_001F7738;
typedef struct {
    Sound *sound;
} SoundSlot;

extern SoundSlot D_001F771C;
extern const Vec3 D_00206D58;
extern const Vec3 D_00206D88;
extern const Vec3 D_00210F50;
extern Object D_00220E40;
extern Particle D_00383788[][150];

extern void func_074DA0(float distance, Marker *marker, const Vec3 *position, const Vec3 *direction, int mode);
extern float func_11E8A8(Path *path, const Vec3 *velocity, const Vec3 *gravity, float speed, float from, float to, float scale);
extern void func_07E070(Object *object, Sound *sound, void **voice, int a3, int a4, int a5, int a6, int a7, float volume, float pitch, float near, float far);
extern void func_184390(Object *object, Particle *particle);
extern void func_184320(Particle *particle);
extern void func_1839D0(Object *object, const Vec3 *position, Particle *particle, int index, float size);
extern void func_1849C0(Particle *particle);
extern void func_1843E0(Object *object, Particle *particle, float radius);
extern void func_184608(Object *object, Particle *particle, float radius);
extern void func_079CF8(Object *object, int notify);
extern void func_183728(Object *object, Particle *particle);
extern void func_184E00(Particle *particle);
extern void func_184500(float radius, Object *object, Particle *particle);

static __inline__ void AddScaledTo(Vec3 *out, const Vec3 *a, float scale)
{
    out->x += a->x * scale;
    out->y += a->y * scale;
    out->z += a->z * scale;
}

static __inline__ void GetPathPosition(Vec3 *out, const Vec3 *start, const Vec3 *velocity, const Vec3 *gravity, float time)
{
    float half = time * 0.5f * time;
    float start_x = start->x;
    float start_y = start->y;
    float start_z = start->z;
    float x = start_x + velocity->x * time + gravity->x * half;
    float y = start_y + velocity->y * time + gravity->y * half;
    float z = start_z + velocity->z * time + gravity->z * half;

    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void PlaySound(Object *object, Sound *sound, void **voice)
{
    if (sound != 0)
        func_07E070(object, sound, voice, 0, 0, 0, 0, 1, sound->volume, sound->pitch, sound->near, sound->far);
}

static __inline__ void Draw(Object *object, const Vec3 *center, Particle *particle, int index, float size)
{
    func_1839D0(object, center, particle, index, size);
}

void func_181D68(Object *object)
{
    Bomb *bomb = object->bomb;
    Vec3 position;

    if (object->state == 1) {
        float size;

        object->timer += bomb->owner->animation->rate * (0.043478261679410934f * 30.0f / 25.0f);
        if (object->timer > 1.0f)
            object->timer = 1.0f;
        position.x = D_00220E40.position.x;
        position.z = D_00220E40.position.z;
        position.y = 26.875999450683594f;
        size = object->timer * -18.0f + 20.0f;
        D_001F7738.width = size;
        D_001F7738.height = size;
        func_074DA0(0.05000000074505806f, &bomb->marker, &position, &D_00206D88, 2);
    } else if (object->state == 2) {
        Particle *particles = D_00383788[bomb->slot];
        float time;
        unsigned int first;
        unsigned int i;
        unsigned int next;

        time = func_11E8A8(&bomb->path, &bomb->velocity, &D_00210F50, (2.5f * STEP), 0.0f, bomb->duration, 1.0f);
        GetPathPosition(&object->position, &bomb->start, &bomb->velocity, &D_00210F50, time);
        if (time == bomb->duration) {
            object->state = 3;
            object->timer = 0.0f;
            object->step = 0;
            PlaySound(object, D_001F771C.sound, 0);
            for (first = bomb->count; first < 150; first++) {
                if (particles[first].position.y < 0.0f)
                    particles[first].position.y = -particles[first].position.y;
            }
        }
        func_184390(object, &particles[bomb->count]);
        for (i = 0; i < bomb->count; i++) {
            func_184320(&particles[i]);
            AddScaledTo(&particles[i].position, &particles[i].heading, 0.18f);
            Draw(object, &D_00206D58, &particles[i], i, 0.30000001192092896f);
        }
        for (next = bomb->count; next < 150; next++) {
            func_184320(&particles[next]);
            Draw(object, &object->position, &particles[next], next, 0.30000001192092896f);
        }
        GetPathPosition(&position, &bomb->start, &bomb->velocity, &D_00210F50, bomb->duration);
        func_074DA0(0.05000000074505806f, &bomb->marker, &position, &D_00206D88, 2);
    } else if (object->state == 3) {
        const Vec3 *center = &object->position;
        Particle *particles;
        unsigned int i;

        object->timer += (1.0f / 25.0f);
        particles = D_00383788[bomb->slot];
        for (i = bomb->count; i < 150; i++) {
            func_184320(&particles[i]);
            func_1849C0(&particles[i]);
            Draw(object, center, &particles[i], i, 0.30000001192092896f);
            func_1843E0(object, &particles[i], 0.30000001192092896f);
        }
        if (object->timer >= 2.0f) {
            object->state = 5;
            object->timer = 0.0f;
            bomb->size = 0.30000001192092896f;
        }
    } else if (object->state == 4) {
        const Vec3 *center;
        Particle *particles;
        unsigned int i;

        object->timer += (1.0f / 75.0f);
        if (object->timer > 1.0f)
            object->timer = 1.0f;
        particles = D_00383788[bomb->slot];
        center = &object->position;
        for (i = 0; i < 150; i++) {
            func_184320(&particles[i]);
            AddScaledTo(&particles[i].position, &particles[i].heading, 0.4f);
            Draw(object, center, &particles[i], i, 0.6000000238418579f);
            func_184608(object, &particles[i], 0.30000001192092896f);
        }
        if (object->timer >= 1.0f) {
            object->state = 5;
            object->timer = 0.0f;
            bomb->size = 0.6000000238418579f;
        }
    } else if (object->state == 5) {
        object->timer += (2.0f / 25.0f);
        if (object->timer >= 1.0f) {
            func_079CF8(object, 1);
        } else {
            float size = (0.009999999776482582f - bomb->size) * object->timer + bomb->size;
            Particle *particles = D_00383788[bomb->slot];
            const Vec3 *center = &object->position;
            unsigned int i;

            for (i = 0; i < 150; i++) {
                func_184320(&particles[i]);
                AddScaledTo(&particles[i].position, &particles[i].heading, 0.18f);
                Draw(object, center, &particles[i], i, size);
            }
        }
    } else if (object->state == 6) {
        object->timer -= bomb->size;
        if (object->timer <= 0.0f) {
            func_079CF8(object, 1);
        } else {
            Particle *particles;
            int budget;
            unsigned int i;

            AddScaledTo(&object->position, &object->forward, bomb->size);
            bomb->size += (0.005555556155741215f * STEP * STEP);
            particles = D_00383788[bomb->slot];
            budget = 4;
            for (i = 0; i < 150; i++) {
                Particle *particle = &particles[i];

                if (particle->timer >= 1.0f) {
                    if (budget != 0) {
                        func_183728(object, particle);
                        budget--;
                    }
                } else {
                    particle->timer += (1.0f / 25.0f);
                    func_184320(particle);
                    func_184E00(particle);
                    Draw(object, 0, particle, i, (1.0f - particle->timer) * 0.6000000238418579f);
                    func_184500(1.0f, object, particle);
                }
            }
        }
    }
}
