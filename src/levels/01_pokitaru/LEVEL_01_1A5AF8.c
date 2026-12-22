/* RAC5 role
 * Symbol: func_1A5AF8
 * Name: UpdateShakeyBush
 * Kind: descriptive
 * Subsystem: Moby classes / ShakeyBush
 * Confidence: high
 * Behavior: Copies the hidden state and the opacity of the owner object. In
 *   the idle state it starts shaking when an object touches the owner's
 *   volume, or when the hero is moving and stands inside the zone described by
 *   the tuning record D_0039709C. While the timer runs it advances the phase,
 *   reduces the amplitude by 3 percent per update and rotates the rest
 *   transform around the stored axis by the resulting sine; when the timer
 *   ends it returns to idle.
 * Evidence: The function is the update callback registered for the class
 *   ShakeyBush. func_01A2A0, func_01A2E0 and func_01A2F0 return the hero
 *   position, movement direction and speed; func_124090 builds an axis
 *   rotation and func_1259F0 multiplies the matrices. The owner pointer is
 *   read for the opacity even when it is null, as in the original.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1A5AF8; one complete USA placement
 */

/* LEVEL_01.REL:0x1A5AF8 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

typedef struct Mat3 {
    Vec4 row[3];
} Mat3;

typedef struct Owner {
    char pad_00[0x45];
    unsigned char state;
    char pad_46[0x2A];
    float alpha;
} Owner;

typedef struct Bush {
    char pad_00[0x40];
    Vec3 dir;
    Owner *owner;
    float phase;
    float speed;
    float amount;
} Bush;

typedef struct Zone {
    Vec4 offset;
    float radius;
    float height;
} Zone;

typedef struct Tuning {
    int w00;
    Zone zone;
} Tuning;

typedef struct Obj {
    Vec3 axis;
    char pad_0C[0x24];
    Vec3 pos;
    char pad_3C[9];
    unsigned char state;
    char pad_46[0xE];
    Bush *data;
    char pad_58[0xC];
    union {
        unsigned int word;
        struct {
            unsigned int lo : 5;
            unsigned int hidden : 1;
            unsigned int b6 : 1;
        } b;
    } flags;
    unsigned int color;
    char pad_6C[4];
    float timer;
} Obj;

extern Tuning *D_0039709C;

extern float sinf(float x);
extern void func_01A2A0(Vec4 *out);
extern char *func_01A2E0(void);
extern float func_01A2F0(float *out);
extern int func_11DE38(Vec3 *a, Vec3 *b, float r1, float r2, float h);
extern void func_124090(void *out, float *axis, float angle);
extern void func_1259F0(void *out, void *a, void *b);
extern void func_126100(Vec4 *dst, void *mat, Vec4 *vec);
extern void *func_16EF10(Owner *o, void *skip, int arg, float f);
extern void func_1A5DE0(unsigned char *a0);
extern int func_1EB278(float v);

static __inline__ void Copy(Vec3 *o, Vec3 *a)
{
    o->x = a->x;
    o->y = a->y;
    o->z = a->z;
}

static __inline__ void Add(Vec3 *o, Vec3 *a, Vec3 *b)
{
    o->x = a->x + b->x;
    o->y = a->y + b->y;
    o->z = a->z + b->z;
}

void func_1A5AF8(Obj *o, float dt)
{
    Bush *bush = o->data;
    Owner *owner = bush->owner;

    if (owner != 0) {
        o->flags.b.hidden = owner->state == 2;
        if (o->flags.word & 0x20) {
            return;
        }
    }
    o->flags.b.b6 = 1;
    o->color = (func_1EB278(owner->alpha + 0.5f) << 24) | 0xFFFFFF;
    switch (o->state) {
    case 0: {
        Vec3 move;

        if (owner != 0 && func_16EF10(owner, 0, (int)&o->pos, 1.0f) != 0) {
            Copy(&bush->dir, &o->axis);
            func_1A5DE0((unsigned char *)o);
            break;
        }
        if (func_01A2F0(&move.x) > 1e-05f) {
            Zone *zone = &D_0039709C->zone;
            Vec4 offset;
            Vec3 center;
            Vec4 hero;

            func_126100(&offset, o, &zone->offset);
            Add(&center, &o->pos, (Vec3 *)&offset);
            func_01A2A0(&hero);
            hero.y += 0.5f;
            if (func_11DE38((Vec3 *)&hero, &center, 0.5f, zone->radius, zone->height) != 0) {
                Copy(&bush->dir, (Vec3 *)func_01A2E0());
                func_1A5DE0((unsigned char *)o);
            }
        }
    }
    case 1:
        o->timer -= dt;
        if (o->timer >= 0.0f) {
            Mat3 turn;
            float angle;

            bush->phase += bush->speed;
            bush->amount *= 0.97f;
            angle = bush->amount * 0.2f * sinf(bush->phase * 12.0f);
            func_124090(&turn, (float *)func_01A2E0(), angle);
            func_1259F0(o, bush, &turn);
        } else {
            o->state = 0;
        }
        break;
    }
}
