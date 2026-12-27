/* RAC5 role
 * Symbol: func_16F080
 * Name: CombineChaseController_update
 * Kind: descriptive
 * Subsystem: Level logic / Combine chase
 * Confidence: high
 * Behavior: Advances the chasing machine of the level. The first pass treats
 *   every row of the field between the object and the machine with twelve
 *   points each; later passes add the speed to the travelled distance, cut the
 *   next row when the machine reaches it by testing twelve points for contact,
 *   and move the next of five track pieces 160 units ahead each time 32 units
 *   have been covered. Returns nothing; does nothing in phase 0.
 * Evidence: The function is the update slot of the class
 *   CombineChaseController; func_003480 returns the leading object whose z
 *   position decides the current row, func_020EE8 tests each point downwards
 *   by 3 units, func_2022F0 is called unless the contact is an object of class
 *   key 0xAE268FFE, and the pieces are taken in turn modulo five. The last
 *   position computed by the function is not used.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x1703A8
 */

/* LEVEL_08.REL:0x1703A8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct Obj Obj;

typedef struct {
    char pad00[0x28];
    void (*refresh)(Obj *o);
} Methods;

typedef struct {
    char pad00[0x10];
    Methods *methods;
    char pad14[0x10];
    unsigned int id;
} Class;

typedef struct {
    void *first;
} Data;

typedef struct {
    float distance;
    float remaining;
    Obj *pieces[5];
    int row;
    unsigned char next;
} State;

struct Obj {
    char pad00[0x30];
    Vec4 pos;
    Class *class;
    char pad44;
    unsigned char phase;
    char pad46[0xE];
    Data *data;
    State *state;
};

typedef struct {
    Vec4 pos;
    Obj *object;
    int kind;
    char pad18[8];
} Contact;

extern float D_0026F568;

extern void func_16F718(void *part);
extern Vec4 *func_003360(void);
extern Obj *func_003480(void);
extern void func_2024A0(Vec4 *pos, float depth);
extern void func_2022F0(Vec4 *pos);
extern int func_020EE8(float *distance, Contact *contact, Vec4 *from, float length, int a, int b);

static inline void Copy(Vec4 *d, const Vec4 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
    d->w = s->w;
}

static inline void MoveNextPiece(Obj *o)
{
    State *state = o->state;
    Obj *piece = state->pieces[state->next];

    piece->pos.z += 160.0f;
    if (piece->class->methods->refresh != 0)
        piece->class->methods->refresh(piece);
    state->next = (state->next + 1u) % 5;
}

void func_16F080(Obj *o)
{
    Data *data = o->data;
    State *state = o->state;
    Vec4 pos;
    Contact contact;
    float distance;
    float speed;
    unsigned int i;
    unsigned int j;
    int row;

    if (o->phase == 0)
        return;
    func_16F718(data->first);
    if (o->phase == 1) {
        float limit = func_003360()->z + D_0026F568;
        int last;

        state->row = o->pos.z * 0.5f;
        last = limit * 0.5f;
        for (; state->row <= last; state->row++) {
            float depth;

            pos.x = o->pos.x - 8.0f;
            pos.y = o->pos.y;
            pos.z = state->row * 2.0f;
            depth = limit - pos.z;
            for (i = 0; i < 12; i++) {
                func_2024A0(&pos, depth);
                pos.x += 1.4545454978942871f;
            }
        }
        o->phase = 2;
    }
    speed = (0.1666666716337204f * STEP);
    if (o->phase == 2)
        speed = 0.21f;
    state->distance += speed;
    row = (func_003480()->pos.z + speed) * 0.5f;
    if (state->row < row) {
        state->row = row;
        pos.x = o->pos.x - 8.0f;
        pos.y = o->pos.y;
        pos.z = row * 2.0f;
        for (j = 0; j < 12; j++) {
            int hit;

            pos.y += 3.0f;
            hit = func_020EE8(&distance, &contact, &pos, 3.0f, 0x107, 0x101);
            pos.y -= 3.0f;
            if (hit == 0 || contact.kind != 2 || contact.object->class->id != 0xAE268FFE)
                func_2022F0(&pos);
            pos.x += 1.4545454978942871f;
        }
    }
    state->remaining -= speed;
    if (state->remaining <= 0.0f) {
        MoveNextPiece(o);
        state->remaining += 32.0f;
    }
    Copy(&pos, &o->pos);
    pos.z += state->distance;
}
