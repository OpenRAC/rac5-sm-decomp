/* RAC5 role
 * Symbol: func_198180
 * Name: UpdateThrownObject
 * Kind: descriptive
 * Subsystem: Level 04 / Thrown objects
 * Confidence: medium
 * Behavior: Moves a thrown object by its velocity and looks for a contact on
 *   the way. A matching target within reach takes the object, which counts a
 *   hit for the thrower and ends the flight. On ground that is nearly level
 *   the object lands: it takes the contact point, turns upright, stops, plays
 *   a sound and the function returns one. Otherwise it bounces off, gravity is
 *   added and its node in the collision tree is refreshed.
 * Evidence: func_198888 stops the object at the first contact, func_19C660
 *   tests whether the target can take it, func_198B60 reflects the velocity,
 *   func_0F6E68 gets the index 30 with the position, and func_098668 inserts
 *   the node in D_00249EF8. The two compared class ids and the meaning of the
 *   fields of D_0024B730 are not known.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x198180; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x198180 */
typedef struct Object Object;
typedef struct Voice Voice;

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    char pad00[0x14];
    float volume;
    float pitch;
    float near_distance;
    float far_distance;
} Sound;

typedef struct {
    char pad00[0xC];
    int field_0C;
    int field_10;
    int field_14;
    char pad18[0x1C];
} Part;

typedef struct {
    char pad00[4];
    Part *parts;
    char pad08[0x1C];
    unsigned int id;
    char pad28[0x17];
    unsigned char kind;
} Class;

typedef struct Node {
    struct Node *next;
    char pad04[8];
    unsigned short short_flags;
    char pad0E;
    unsigned char tree;
    Object *owner;
    struct Node *previous;
} Node;

typedef struct {
    char pad00[4];
    Node node;
    char pad1C[0x10];
    Vec3 position;
    Vec3 velocity;
    char pad44[0x10];
    Object *thrower;
    char pad58[0x8C];
    int hits;
} State;

struct Object {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
    Class *type;
    unsigned char part;
    unsigned char mode;
    char pad46[0x12];
    State *state;
    char pad5C[8];
    unsigned int flags;
    unsigned int target;
};

typedef struct {
    Vec4 normal;
    Object *object;
    int kind;
} Contact;

typedef struct {
    char data[0x68];
} Tree;

typedef struct {
    char pad00[8];
    unsigned char fed;
    char pad09[3];
    unsigned char stage;
} Progress;

extern unsigned int D_0020D138;
extern Sound *D_00221E18;
extern Vec3 D_002317F8;
extern Vec3 D_00231808;
typedef struct {
    int state;
} Mission;

extern Mission D_00234170;
extern Tree D_00249EF8[];
extern Progress D_0024B730;
typedef struct {
    Sound *land;
} ThrowSounds;

extern ThrowSounds D_0024D8E0;

extern float sqrtf(float x);
extern int SND_PlayPositionalSound(void *sound, const void *position, float volume, void *link, unsigned int flags)
    __asm__("SND_PlayPositionalSound__FP9GDE_SoundPC4VEC3fPP14SND_PositionalUi");
extern void func_034D88(Object *object, const Vec3 *in, Vec4 *out);
extern int func_034E18(Object *object, void *first, void *second);
extern int func_034F30(Object *object, State *state);
extern void func_035400(Object *object, State *state);
extern void func_083E30(Object *object, Sound *sound, float volume, float pitch, float near_distance, float far_distance, Voice **handle, int loop, int c4,
                        int b1, unsigned char priority, int b0);
extern int func_0851A0(Vec4 *low, Vec4 *high, Object *object);
extern void func_098668(Tree *tree, Node *node, Vec4 *low, Vec4 *high, unsigned int flags);
extern void func_0F6E68(unsigned int index, Vec4 *position);
extern int func_198888(Object *object, State *state, Vec4 *from, Vec4 *to, Vec4 *point, Contact *contact);
extern void func_198B60(Object *object, State *state, Contact *contact, Vec4 *point, Vec4 *to, Vec4 *from);
extern int func_19C660(Object *object, Vec4 *point);

static __inline__ void Add(Vec3 *out, const Vec3 *in)
{
    out->x += in->x;
    out->y += in->y;
    out->z += in->z;
}

static __inline__ void Copy(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Copy3(Vec4 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void CopyVelocity(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Cross(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ float Dot(const Vec4 *a, const Vec4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Scale(Vec4 *v, float s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static __inline__ void Normalize(Vec4 *v)
{
    float squared = Dot(v, v);

    if (squared < 2.3841858e-07f)
        return;
    Scale(v, 1.0f / sqrtf(squared));
}

static __inline__ void PlaySound(Object *object, Sound *sound, Voice **handle, int loop, int c4, int b1, unsigned char priority, int b0)
{
    if (sound != 0)
        func_083E30(object, sound, sound->volume, sound->pitch, sound->near_distance, sound->far_distance, handle, loop, c4, b1, priority, b0);
}

static __inline__ unsigned int NodeFlags(const Object *object)
{
    const Part *part = &object->type->parts[object->part];
    unsigned int base = object->flags & 0x1420;
    unsigned int plain = base | 1;
    unsigned int flags = base | 0x81;

    if (part->field_0C == 0)
        flags = plain;
    if (part->field_10 != 0)
        flags |= 0x100;
    if (part->field_14 != 0)
        flags |= 0x200;
    if (object->type->kind == 1)
        flags |= 0x800;
    if ((object->flags >> 3) & 1)
        flags |= 0x400;
    return flags;
}

static __inline__ int IsLarge(const Vec4 *low, const Vec4 *high)
{
    float width = high->x - low->x;
    float depth = high->z - low->z;

    if (width > 8.0f || depth > 8.0f)
        return 1;
    return 0;
}

static __inline__ void Unlink(Node *node)
{
    if (node->previous != 0) {
        node->previous->next = node->next;
        if (node->next != 0)
            node->next->previous = node->previous;
        node->previous = 0;
    }
}

static __inline__ void Insert(Node *node, Vec4 *low, Vec4 *high, int tree, unsigned int flags)
{
    Unlink(node);
    node->tree = tree;
    func_098668(&D_00249EF8[tree], node, low, high, flags);
}

static __inline__ void UpdateNode(Node *node, unsigned int flags)
{
    Vec4 low;
    Vec4 high;

    if (func_0851A0(&low, &high, node->owner))
        Insert(node, &low, &high, IsLarge(&low, &high), flags);
    else
        Unlink(node);
}

int func_198180(Object *object, void *first, void *second, Object **hit)
{
    State *state = object->state;
    Contact contact;
    Vec4 point;
    Vec4 to;
    Vec4 from;
    float height;

    func_034D88(object, &state->position, &from);
    Add(&state->position, &state->velocity);
    func_034D88(object, &state->position, &to);
    height = to.y;
    if (func_198888(object, state, &from, &to, &point, &contact)) {
        if (contact.kind == 2) {
            if (hit != 0)
                *hit = contact.object;
            if (contact.object->type->id == 0xD25FE964 && func_19C660(contact.object, &to)) {
                Object *thrower;

                if (D_00221E18 != 0)
                    SND_PlayPositionalSound(D_00221E18, &object->position, 0.0f, 0, D_0020D138);
                thrower = object->state->thrower;
                thrower->state->hits++;
                if (D_00234170.state == 4 && (unsigned int)(D_0024B730.stage - 1) < 0x3F && thrower->type->id == 0xDAC6B9D8)
                    D_0024B730.fed++;
                func_0F6E68(30, &to);
                object->flags |= 0x40;
                object->mode = 5;
                object->target = 0xFFFFFFFF;
                UpdateNode(&state->node, NodeFlags(object) | 0x10);
                return 0;
            }
        }
        if (contact.normal.y >= 0.9f) {
            if (contact.kind == 2 && !func_034E18(contact.object, first, second)) {
                func_198B60(object, state, &contact, &point, &to, &from);
            } else {
                Copy(&object->position, &point);
                CopyVelocity(&state->velocity, &D_002317F8);
                Copy3(&object->up, &D_00231808);
                Cross(&object->forward, &object->right, &object->up);
                Normalize(&object->forward);
                Cross(&object->right, &object->up, &object->forward);
                PlaySound(object, D_0024D8E0.land, 0, 0, 0, 0, 0, 1);
                func_035400(object, state);
                return 1;
            }
        } else {
            func_198B60(object, state, &contact, &point, &to, &from);
        }
    }
    state->position.x = to.x;
    state->position.y += to.y - height;
    state->position.z = to.z;
    if (!func_034F30(object, state))
        Copy3(&object->position, &state->position);
    state->velocity.y -= 0.01088889f;
    UpdateNode(&state->node, NodeFlags(object) | 0x10);
    return 0;
}
