/* RAC5 role
 * Symbol: func_03B778
 * Name: ProbeGadgetReach
 * Kind: descriptive
 * Subsystem: Player / Gadget probe
 * Confidence: medium
 * Behavior: Takes the reach of the held gadget, the normal or the upgraded
 *   value, and casts it from the player at the given height along the facing
 *   direction. Nothing happens without a reach, without a hit, or on an object
 *   whose model kind is not 5. When the surface is steep it stores the hit
 *   point and the normal and sets the hit flag of the player. When bit 4 of
 *   the player state is set it also moves the player out along the flat
 *   normal, at most 0.1 units.
 * Evidence: func_01E990 returns the gadget record of an id and level,
 *   func_01F208 tests its upgrade level, func_01BBD0 is the ray query that
 *   fills distance and contact. The same flag, point and normal at 0x9E8 to
 *   0xA00 are read as the aim point by LEVEL_01:0x174298. The meaning of the
 *   second float of the caller is not known.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x03B778, LEVEL_21.REL + 0x03B778; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x03B778 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[0x3F];
    unsigned char kind;
} Model;

typedef struct {
    char pad_00[0x40];
    Model *model;
} Object;

typedef struct {
    Vec3 normal;
    unsigned short flags;
    char pad_0E[2];
    Object *object;
    int kind;
} Contact;

typedef struct {
    char pad_00[8];
    float reach;
    float upgraded_reach;
} Gadget;

typedef struct {
    char pad_000[0x20];
    Vec3 forward;
    char pad_02C[4];
    Vec3 pos;
    char pad_03C[0xBC];
    int level;
    char pad_0FC[0x86C];
    long state;
    char pad_970[0x30];
    int gadget;
    char pad_9A4[0x44];
    char has_hit;
    char pad_9E9[3];
    Vec3 hit_point;
    Vec3 hit_normal;
} Player;

extern float sqrtf(float x);
extern int func_01BBD0(float *distance, Contact *contact, const float *origin, const float *direction, float length, unsigned int filter_mask, unsigned int filter_value, unsigned int reject_flags);
extern int func_01E990(int gadget, int level);
extern int func_01F208(int gadget, int level);

static __inline__ void Copy(Vec3 *out, const Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Scale(Vec3 *out, const Vec3 *v, float k)
{
    out->x = k * v->x;
    out->y = k * v->y;
    out->z = k * v->z;
}

static __inline__ void ScaleBy(Vec3 *v, float k)
{
    v->x *= k;
    v->y *= k;
    v->z *= k;
}

static __inline__ void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Normalize(Vec3 *v)
{
    float length = sqrtf(Dot(v, v));

    Scale(v, v, 1.0f / length);
}

static __inline__ void Probe(Player *player, float reach, float height)
{
    Vec3 origin;
    Vec3 direction;
    Contact contact;
    Vec3 offset;
    float distance;
    float push;
    int pushes;

    Copy(&origin, &player->pos);
    origin.y += height;
    Copy(&direction, &player->forward);
    if (!func_01BBD0(&distance, &contact, &origin.x, &direction.x, reach, 0x68, 0, 0))
        return;
    if (!(distance > 0.0f))
        return;
    if (contact.kind == 2 && contact.object->model->kind != 5)
        return;
    pushes = (int)(player->state >> 4) & 1;
    if (contact.kind == 1 && (contact.flags & 4))
        pushes = 0;
    if (!(__builtin_fabsf(contact.normal.y) < 0.707099974155426f))
        return;
    if (pushes) {
        offset.x = contact.normal.x;
        offset.z = contact.normal.z;
        offset.y = 0.0f;
        Normalize(&offset);
        push = __builtin_fabsf(Dot(&offset, &direction) * (reach - distance));
        if (push > 0.1f)
            push = 0.1f;
        ScaleBy(&offset, push);
        Add(&player->pos, &player->pos, &offset);
    }
    Scale(&offset, &direction, distance);
    Add(&player->hit_point, &origin, &offset);
    Copy(&player->hit_normal, &contact.normal);
    player->has_hit = 1;
}

void func_03B778(Player *player, float height, float radius)
{
    Gadget *gadget = (Gadget *)func_01E990(player->gadget, player->level);
    float reach;

    if (func_01F208(player->gadget, player->level)) {
        if (gadget->upgraded_reach == 0.0f)
            return;
        reach = gadget->upgraded_reach;
    } else {
        if (gadget->reach == 0.0f)
            return;
        reach = gadget->reach;
    }
    Probe(player, reach, height);
}
