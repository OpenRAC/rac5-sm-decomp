/* RAC5 role
 * Symbol: func_1D6698
 * Name: ResolveDerbyContact
 * Kind: descriptive
 * Subsystem: Metalis / Vehicle collision
 * Confidence: medium
 * Behavior: Handles one contact of a pair of bodies in the horizontal plane.
 *   It scales the contact velocity by the contact mass, takes the part that
 *   goes against the given direction as an impulse (never negative), adds a
 *   share of the remaining velocity when the bodies approach and a quarter of
 *   the normal part, and passes the impulse and the contact position to the
 *   push callback of the body's mover. When sound is allowed and the speed
 *   into the contact is at least about 0.067 it plays the hit sound at that
 *   position.
 * Evidence: The callers LEVEL_04_1D64E8 and LEVEL_04_1D6BC8 pass the two
 *   contacts by index with a unit direction and a sound flag. The push
 *   callback is the second word of the mover record and gets the body, 0, the
 *   impulse, the position and 0. The names mass and depth follow from the
 *   arithmetic only.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1D6698; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x1D6698 */
typedef struct Vec2 { float x; float y; } Vec2;
typedef struct Vec3 { float x; float y; float z; } Vec3;
typedef struct Contact { char pad_00[8]; Vec2 vel; float mass; float depth; } Contact;
typedef struct Body { char pad_00[0x30]; Vec3 pos; } Body;
typedef struct Mover { char pad_00[4]; void (*push)(Body *body, int a, Vec2 *impulse, Vec2 *pos, int b); } Mover;
typedef struct Slot { Body *body; Mover *mover; } Slot;
typedef struct World { char pad_00[0x58]; Slot *slots; } World;

extern int D_0022270C;
extern int D_0020D138;

extern void SND_PlayPositionalSound__FP9GDE_SoundPC4VEC3fPP14SND_PositionalUi(int sound, float *pos, float volume, int handle, int flags);

static __inline__ float *MaxRef(float *a, float *b)
{
    return *a > *b ? a : b;
}

static __inline__ void Mul2(Vec2 *out, Vec2 *a, float k)
{
    out->x = k * a->x;
    out->y = k * a->y;
}

static __inline__ void Add2(Vec2 *out, Vec2 *a, Vec2 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
}

static __inline__ void AddMul2(Vec2 *out, Vec2 *a, float k)
{
    out->x = out->x + a->x * k;
    out->y = out->y + a->y * k;
}

static __inline__ float Dot2(Vec2 *a, Vec2 *b)
{
    return a->x * b->x + a->y * b->y;
}

void func_1D6698(World *w, Contact *contacts, int idx, Vec2 *dir, int play)
{
    Vec2 impulse;
    Vec2 vel;
    Vec2 sum;
    Vec2 pos;
    Vec3 soundPos;
    float into;
    float zero;
    float along;
    Slot *s;
    Vec3 *p;

    s = &w->slots[idx];
    along = Dot2(&contacts[idx].vel, dir);
    Mul2(&vel, &contacts[idx].vel, contacts[idx].mass);
    into = -Dot2(&vel, dir);
    zero = 0.0f;
    Mul2(&impulse, dir, *MaxRef(&into, &zero));
    Add2(&sum, &impulse, &vel);
    if (along < 0.0f)
        AddMul2(&impulse, &sum, along * 0.75f);
    if (0.0f < into)
        AddMul2(&impulse, dir, into * 0.25f);
    p = &s->body->pos;
    pos.x = p->x + dir->x * -contacts[idx].depth;
    pos.y = p->z + dir->y * -contacts[idx].depth;
    s->mover->push(s->body, 0, &impulse, &pos, 0);
    if (play != 0 && 0.06666667f <= into) {
        soundPos.x = pos.x;
        soundPos.z = pos.y;
        soundPos.y = p->y;
        if (D_0022270C != 0)
            SND_PlayPositionalSound__FP9GDE_SoundPC4VEC3fPP14SND_PositionalUi(D_0022270C, &soundPos.x, 0.0f, 0, D_0020D138);
    }
}
