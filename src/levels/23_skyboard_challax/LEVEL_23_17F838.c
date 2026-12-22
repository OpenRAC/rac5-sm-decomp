/* RAC5 role
 * Symbol: func_17F838
 * Name: SpawnRatchetDecoy
 * Kind: descriptive
 * Subsystem: Weapons / Decoy
 * Confidence: high
 * Behavior: Creates the Ratchet decoy of a weapon and returns it, or nothing
 *   when the spot is blocked or no object is free. The spot is a random point
 *   near the owner, ahead and to the side. The decoy faces away from the
 *   surface normal that was hit, toward an enemy, or in the direction of the
 *   owner. It is lowered to the ground, attached to the object below when that
 *   object may carry others and has a clean frame, gets a second object as its
 *   shell, is registered in the world grid and starts with two flash rings,
 *   three spawn slots and a life of 900 frames.
 * Evidence: The update function of the same record (LEVEL_01_19F088) is the
 *   inner part of the Ratchet decoy and uses the shell, the parent, the two
 *   rings, the three slots and the timer set here. func_01F0E8 is the path
 *   test and is called for the way to the owner and for the ground,
 *   func_073978 creates an object from a model, func_08AF90 adds a node to a
 *   grid. The meaning of the model kinds 1, 4 and 9 is taken from the tests
 *   only.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x17F838; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x17F838 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 right, up, forward, position;
} Matrix;

typedef struct {
    char pad00[0x24];
    unsigned int hash;
    char pad28[0x1C];
} Model;

typedef struct {
    char pad00[0x34];
    Model *models;
    unsigned int count;
} ModelTable;

typedef struct {
    char pad00[0x0C];
    int flag0C;
    int flag10;
    int flag14;
    char pad18[0x1C];
} ModelEntry;

typedef struct {
    char pad00[0x3C];
    unsigned int flags;
} ClassData;

typedef struct {
    char pad00[4];
    ModelEntry *entries;
    char pad08[8];
    ClassData *data;
    char pad14[0x2B];
    unsigned char kind;
} Class;

typedef struct Object Object;

typedef struct Node Node;
struct Node {
    Node *next;
    char pad04[0x0A];
    unsigned char kind;
    unsigned char far;
    Object *owner;
    Node **link;
};

typedef struct {
    char pad00[0x24];
} Ring;

typedef struct {
    char pad00[0x3C];
} Slot;

typedef struct {
    Object *owner;
    Node node;
    Object *weapon;
    Object *shell;
    float fade;
    Object *parent;
    char local[0x30];
    char pose[0x30];
    Ring rings[2];
    Slot slots[3];
    unsigned char spawning;
    unsigned char first_active;
    unsigned char second_active;
} Decoy;

struct Object {
    Matrix matrix;
    Class *model;
    unsigned char index;
    unsigned char mode;
    char pad46[0x12];
    Decoy *state;
    char pad5C[8];
    unsigned int flags;
    char pad68[8];
    float timer;
};

typedef struct {
    char pad00[0x10];
    Object *object;
    int kind;
    char pad18[8];
} Contact;

typedef struct {
    char pad00[0x68];
} Grid;

typedef struct {
    char pad00[0x10];
    int id;
} SlotSource;

extern ModelTable *D_001DA190;
extern SlotSource D_001DBE58;
extern Ring D_001DBEA0;
extern int D_001DBECC;
extern const Vec4 D_001EB008;
extern Grid D_001FCB78[];

extern int rand(void);
extern float sinf(float x);
extern float cosf(float x);
extern float sqrtf(float x);
extern int func_01F0E8(float distance, float *out, Contact *contact, const Vec4 *start, const Vec4 *direction, unsigned int mask, unsigned int filter,
                       unsigned int reject);
extern Object *func_073978(Model *model, unsigned int hash, Matrix *matrix, int alpha);
extern void func_073A88(Object *object, int notify);
extern void func_1149B0(char *out, Object *object);
extern void func_117540(Matrix *out, Object *object, int mode);
extern void func_118E40(char *out, Object *object, Matrix *matrix);
extern int func_078CC8(Vec4 *low, Vec4 *high, Object *object);
extern void func_08AF90(Grid *grid, Node *node, Vec4 *low, Vec4 *high, unsigned int flags);
extern void func_1809F0(Ring *ring, Ring *source);
extern void func_067680(Slot *slot, SlotSource *source, Vec4 *from, Vec4 *to, Vec4 *up);

static __inline__ void Copy(Vec4 *out, const Vec4 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static __inline__ void CopyAll(Vec4 *out, const Vec4 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
    out->w = a->w;
}

static __inline__ void AddScaledTo(Vec4 *out, const Vec4 *a, float scale)
{
    out->x += a->x * scale;
    out->y += a->y * scale;
    out->z += a->z * scale;
}

static __inline__ void AddScaled(Vec4 *out, const Vec4 *a, const Vec4 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void Subtract(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Negate(Vec4 *out, const Vec4 *a)
{
    out->x = -a->x;
    out->y = -a->y;
    out->z = -a->z;
}

static __inline__ void Cross(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Scale(Vec4 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void Unit(Vec4 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (square < 2.384185791015625e-07f)
        return;
    Scale(v, 1.0f / sqrtf(square));
}

static __inline__ void BuildAxes(Matrix *matrix)
{
    Cross(&matrix->right, &D_001EB008, &matrix->forward);
    matrix->right.w = 0.0f;
    Unit(&matrix->right);
    Cross(&matrix->up, &matrix->forward, &matrix->right);
    matrix->up.w = 0.0f;
}

static __inline__ float NormalizeTo(Vec4 *out, const Vec4 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float scale;

    if (square < 2.384185791015625e-07f) {
        Copy(out, v);
        return 0.0f;
    }
    length = sqrtf(square);
    scale = 1.0f / length;
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
    return length;
}

static __inline__ void RandomRing(Vec4 *out)
{
    float angle = (float)rand() * 4.656612873077393e-10f;

    angle = angle + angle;
    angle = angle * 3.1415927410125732f;
    out->x = cosf(angle);
    out->z = sinf(angle);
}

static __inline__ Model *FindModel(unsigned int hash)
{
    unsigned int i;

    for (i = 0; i < D_001DA190->count; i++) {
        if (D_001DA190->models[i].hash == hash)
            return &D_001DA190->models[i];
    }
    return 0;
}

static __inline__ Object *Create(unsigned int hash, Matrix *matrix)
{
    Model *model = FindModel(hash);

    if (model == 0)
        return 0;
    return func_073978(model, hash, matrix, 0xFF);
}

static __inline__ int IsUnit(const Vec4 *v)
{
    return __builtin_fabsf(v->x * v->x + v->y * v->y + v->z * v->z - 1.0f) <= 0.00001f;
}

static __inline__ void InitNode(Node *node, Object *owner, int kind)
{
    node->kind = kind;
    node->owner = owner;
    node->link = 0;
    node->next = 0;
}

static __inline__ unsigned int NodeFlags(Object *object)
{
    Class *model = object->model;
    ModelEntry *entry = &model->entries[object->index];
    unsigned int flags = object->flags;
    unsigned int bits = (flags & 0x1420) | 1;

    if (entry->flag0C != 0)
        bits |= 0x80;
    if (entry->flag10 != 0)
        bits |= 0x100;
    if (entry->flag14 != 0)
        bits |= 0x200;
    if (model->kind == 1)
        bits |= 0x800;
    if ((flags >> 3) & 1)
        bits |= 0x400;
    return bits;
}

static __inline__ int IsFar(Vec4 *low, Vec4 *high)
{
    float dx = high->x - low->x;
    float dz = high->z - low->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ void AddNode(Node *node, unsigned int flags)
{
    Vec4 low;
    Vec4 high;

    if (func_078CC8(&low, &high, node->owner) != 0) {
        int far = IsFar(&low, &high);

        node->far = far;
        func_08AF90(&D_001FCB78[far], node, &low, &high, flags);
    }
}

static __inline__ void CopyTransform(float *dst, const float *src)
{
    dst[8] = src[8];
    dst[9] = src[9];
    dst[10] = src[10];
    dst[11] = src[11];
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    dst[4] = src[4];
    dst[5] = src[5];
    dst[6] = src[6];
    dst[7] = src[7];
    dst[12] = src[12];
    dst[13] = src[13];
    dst[14] = src[14];
    dst[15] = src[15];
}

Object *func_17F838(Object *weapon, Object *target, const Vec4 *normal)
{
    Matrix matrix;
    Vec4 position;
    Vec4 ring;
    Vec4 direction;
    Vec4 start;
    Contact contact;
    Contact ground;
    Vec4 top;
    Vec4 down;
    float distance;
    float reached;
    float depth;
    Object *owner = weapon->state->owner;
    Object *object;
    Object *shell;
    Decoy *decoy;
    unsigned int i;

    Copy(&position, &owner->matrix.position);
    RandomRing(&ring);
    AddScaledTo(&position, &owner->matrix.forward, __builtin_fabsf(ring.z) * 2.0f);
    AddScaledTo(&position, &owner->matrix.right, ring.x * 4.0f);
    if (target != 0 && target->model->kind == 9 && normal != 0) {
        Negate(&matrix.forward, normal);
        Unit(&matrix.forward);
    } else if (target != 0 && target->model->kind == 1) {
        Subtract(&matrix.forward, &target->matrix.position, &position);
        matrix.forward.y = 0.0f;
        Unit(&matrix.forward);
    } else {
        CopyAll(&matrix.forward, &owner->matrix.forward);
    }

    Subtract(&direction, &owner->matrix.position, &position);
    distance = NormalizeTo(&direction, &direction);
    start.x = position.x;
    start.y = position.y + 0.75f;
    start.z = position.z;
    if (func_01F0E8(distance, &reached, &contact, &start, &direction, 0x868, 0, 0) && reached > 0.0f) {
        switch (contact.kind) {
        case 1:
            return 0;
        case 2:
            if (contact.object->model->kind == 4)
                return 0;
            break;
        }
    }

    BuildAxes(&matrix);
    Copy(&matrix.position, &position);
    matrix.position.w = 1.0f;
    matrix.right.w = 0.0f;
    matrix.up.w = 0.0f;
    matrix.forward.w = 0.0f;
    object = Create(0x0805C334, &matrix);
    if (object == 0)
        return 0;

    decoy = object->state;
    decoy->weapon = weapon;
    decoy->fade = 255.0f;
    decoy->owner = owner;
    decoy->first_active = 0;
    decoy->second_active = 0;
    depth = 50.0f;
    ground.kind = 0;
    AddScaled(&top, &matrix.position, &matrix.up, 0.30000001192092896f);
    Negate(&down, &matrix.up);
    if (func_01F0E8(10.0f, &depth, &ground, &top, &down, 0x868, 0, 0) && ground.kind != 0) {
        AddScaledTo(&object->matrix.position, &down, depth - 0.30000001192092896f);
        if (ground.kind == 2) {
            Object *parent = ground.object;

            if ((parent->model->data->flags & 8) && (unsigned char)IsUnit(&parent->matrix.right) && (unsigned char)IsUnit(&parent->matrix.up)
                && (unsigned char)IsUnit(&parent->matrix.forward)) {
                Matrix inverse;

                decoy->parent = parent;
                func_1149B0(decoy->local, parent);
                func_117540(&inverse, decoy->parent, 0);
                func_118E40(decoy->pose, object, &inverse);
            } else {
                decoy->parent = 0;
            }
        } else {
            decoy->parent = 0;
        }
    } else {
        decoy->parent = 0;
    }

    shell = Create(0x11ECC0AC, &matrix);
    decoy->shell = shell;
    if (shell == 0) {
        func_073A88(object, 1);
        return 0;
    }
    CopyTransform((float *)shell, (const float *)object);
    InitNode(&decoy->node, object, 2);
    AddNode(&decoy->node, NodeFlags(object));
    func_1809F0(&decoy->rings[0], &D_001DBEA0);
    func_1809F0(&decoy->rings[1], &D_001DBEA0);
    object->timer = 900.0f;
    object->mode = 0;
    object->flags |= 0x20;
    decoy->shell->flags |= 0x20;
    for (i = 0; i < 3; i++)
        func_067680(&decoy->slots[i], &D_001DBE58, &owner->matrix.position, &object->matrix.position, &owner->matrix.up);
    decoy->spawning = 1;
    D_001DBECC++;
    return object;
}
