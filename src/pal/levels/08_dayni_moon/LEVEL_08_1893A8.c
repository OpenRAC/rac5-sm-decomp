/* RAC5 role
 * Symbol: func_1893A8
 * Name: EnergyBlade_Update
 * Kind: descriptive
 * Subsystem: Weapons / Energy blade
 * Confidence: high
 * Behavior: Per-frame update of an energy blade. In phase 0 its extension
 *   grows by 1/15 per frame up to 1, in phase 2 it shrinks by 1/25 and the
 *   matrix is scaled with it until the object is removed. In flight mode the
 *   blade is swept along its forward axis against the shapes of the target; a
 *   hit is reported through func_040D98 and removes the blade, otherwise it
 *   moves and starts to shrink when its flight time runs out. The trail
 *   functions run at the end.
 * Evidence: Installed as the EnergyBlade::update callback; func_0208C0 is
 *   the accepted sweep against a shape list, func_18A400 and func_18A090
 *   rebuild the trails and func_189890 is queued when the queue at D_00250B00
 *   is empty. The use of the copied position is unknown.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x18A6E8
 */

/* LEVEL_08.REL:0x18A6E8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    int type;
    float values[9];
} Shape;

typedef struct {
    unsigned char count;
    char pad_01[3];
    Shape *shapes;
} Collision;

typedef struct {
    char pad_00[0x10];
    Collision *collision;
    char pad_14[0x20];
} Model;

typedef struct {
    char pad_00[4];
    Model *models;
} Class;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 pos;
    Class *class;
    unsigned char model;
    unsigned char mode;
    unsigned char phase;
    char pad_47[0x11];
    float *extension;
    char pad_5C[8];
    unsigned int flags;
    char pad_68[8];
    float flight_time;
} Blade;

typedef struct {
    int count;
} Queue;

extern Queue D_00250B00;
extern int D_003E6B98;
extern Blade *D_0028496C[];
extern float D_0026C140[];

extern void func_189890(void *context);
extern void func_0A1578(void (*fn)(void *context), int rec, unsigned int flags, unsigned int slot);
extern void func_0845F8(Blade *o, int a);
extern void func_084758(Blade *o);
extern void func_13A300(int a, Blade *o, float x, float y, float z);
extern float func_0274E8(void);
extern int func_0208C0(float *out, Vec4 *b, Vec4 *c, Vec4 *d, Shape *items, int n, Blade *v, float x);
extern int func_0288B8(void);
extern int func_040D98(int first, int second, Vec4 *third, Vec4 *fourth, Blade *fifth, float amount);
extern void func_18A400(Blade *blade);
extern void func_18A090(Blade *blade);

static __inline__ void Copy(Vec4 *d, Vec4 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
    d->w = s->w;
}

static __inline__ void Advance(Vec4 *pos, Vec4 *dir, float dist)
{
    pos->x += dir->x * dist;
    pos->y += dir->y * dist;
    pos->z += dir->z * dist;
}

static __inline__ unsigned char HitsTarget(Vec4 *hit, Vec4 *pos, Vec4 *dir, float dist)
{
    float fraction;
    Blade *target;
    Collision *collision;

    target = D_0028496C[0];
    collision = target->class->models[target->model].collision;
    return func_0208C0(&fraction, hit, pos, dir, collision->shapes, collision->count, target, dist);
}

void func_1893A8(Blade *blade)
{
    float *extension;
    float old;
    float scale;
    float dist;
    Vec4 hit;
    Vec4 last;

    extension = blade->extension;
    if (D_00250B00.count == 0) {
        func_0A1578(func_189890, 0, D_003E6B98, 0);
    }
    if (blade->phase == 0) {
        *extension += (2.0f / 25.0f);
        if (*extension >= 1.0f) {
            *extension = 1.0f;
            blade->phase = 1;
        }
    } else if (blade->phase == 2) {
        old = *extension;
        *extension = old - (1.0f / 25.0f);
        if (*extension <= 0.0f) {
            func_0845F8(blade, 1);
            return;
        }
        scale = *extension / old;
        func_13A300(0, blade, scale, scale, scale);
    }
    if (blade->mode == 2) {
        dist = func_0274E8() * (1.3333334f * STEP);
        blade->flight_time -= 1.0f;
        if (HitsTarget(&hit, &blade->pos, &blade->forward, dist)) {
            func_040D98(3, 1, &blade->pos, &blade->forward, blade, D_0026C140[func_0288B8()]);
            func_0845F8(blade, 1);
            if (blade->flags & 6) {
                func_084758(blade);
            }
        } else {
            Copy(&last, &blade->pos);
            Advance(&blade->pos, &blade->forward, dist);
            if (blade->flight_time <= 0.0f) {
                blade->phase = 2;
            }
            func_18A400(blade);
        }
    } else {
        func_18A090(blade);
    }
}
