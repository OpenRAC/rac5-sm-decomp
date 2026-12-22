/* RAC5 role
 * Symbol: func_1870E0
 * Name: TraceBeamDamage
 * Kind: descriptive
 * Subsystem: Weapons / Beam
 * Confidence: medium
 * Behavior: Updates a damaging beam. On most calls it traces 25 units
 *   against the world and keeps the hit distance as the beam length. It then
 *   calls the hit method of every actor the segment touches, and tests the two
 *   player targets as spheres of radius 0.5; a hit applies the damage of the
 *   current game level and difficulty, and a result of 4 shortens the beam to
 *   the point in front of the target.
 * Evidence: The damage comes from the table indexed by the current level
 *   number and func_026840 (difficulty), and D_00221EC0 holds the player
 *   record used by the accepted player functions. Bit 42 of the player flags
 *   skips the second target; what this second target is comes only from
 *   func_018B30 and is not certain.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x1870E0; one complete USA placement
 */

/* LEVEL_06.REL:0x1870E0 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Vec4 {
    float x, y, z, w;
} Vec4;

typedef struct Settings {
    char pad_00[0x2C];
    int search_2C;
} Settings;

typedef struct Beam {
    char pad_00[0x5C];
    Vec3 origin_5C;
    char pad_68[0xB0 - 0x68];
    float length_B0;
    Vec3 direction_B4;
    char pad_C0[0xD8 - 0xC0];
    unsigned char traces_D8;
} Beam;

typedef struct Object {
    char pad_00[0x54];
    Settings *settings_54;
    Beam *beam_58;
} Object;

typedef struct Contact {
    char pad_00[0x14];
    int object_14;
} Contact;

typedef struct Line {
    Vec3 start;
    Vec3 end;
    Vec3 delta;
} Line;

typedef struct Actor Actor;

typedef struct ActorClass {
    char pad_00[0x20];
    int (*hit_20)(Actor *actor, int kind, int count, Vec3 *start, Vec3 *delta, Object *source, float amount);
} ActorClass;

struct Actor {
    char pad_00[0x40];
    ActorClass *class_40;
};

typedef struct Player {
    char pad_00[0x30];
    Vec4 position_30;
    char pad_40[0x960 - 0x40];
    unsigned long flags_960;
} Player;

typedef struct DamageTable {
    char pad_00[0x20];
    char rows_20[1];
} DamageTable;

extern Player D_00221EC0;
extern Vec3 D_00227600;
extern DamageTable D_00208C80;
extern int D_00209670;
extern int func_01F4E0(float length, float *distance, Contact *contact, Vec3 *origin, Vec3 *direction, int mask, int first, int second);
extern unsigned int func_15E060(Actor **results, int search, Object *ignored, Vec3 *start, Vec3 *end);
extern int func_1112F0(Vec3 *origin, Vec3 *direction, Vec4 *center, float length, float square_radius);
extern int func_026840(void);
extern int func_0383B8(float damage, int element, int hit_class, Vec3 *point, Vec3 *direction, Object *source);
extern int func_018CB0(int kind, int count, Vec3 *origin, Vec3 *direction, Object *source, float amount, float raise);
extern void func_018B30(Vec4 *position);

static __inline__ void Copy(Vec3 *out, Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Scale(Vec3 *out, float k, Vec3 *in)
{
    out->x = k * in->x;
    out->y = k * in->y;
    out->z = k * in->z;
}

static __inline__ void Add(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Subtract(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float Dot(Vec3 *a, Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Copy4(Vec4 *out, Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void ShortenBeam(Beam *beam, Vec3 *offset)
{
    float distance;
    float low;
    float high;
    float *distance_out = &distance;
    float *low_out = &low;
    float *high_out = &high;
    float *nearest;
    float zero = 0.0f;

    *high_out = beam->length_B0;
    Subtract(offset, &D_00227600, &beam->origin_5C);
    *distance_out = Dot(offset, &beam->direction_B4);
    *low_out = zero;
    if (distance < low)
        nearest = &low;
    else if (high < distance)
        nearest = &high;
    else
        nearest = &distance;
    beam->length_B0 = *nearest;
}

/* The rows hold 64 bytes per game level and 16 bytes per difficulty. */
static __inline__ float DamageAmount(void)
{
    DamageTable *table = &D_00208C80;
    int offset = func_026840() * 16 + 4;
    char *row = table->rows_20;

    offset += (D_00209670 - 1) * 64;
    return *(float *)(row + offset);
}

void func_1870E0(Object *object, Contact *contact)
{
    Beam *beam = object->beam_58;
    Settings *settings = object->settings_54;
    Line line;
    Actor *actors[12];
    Vec4 target;
    Vec3 offset;
    unsigned int count;
    unsigned int i;
    Player *player;

    contact->object_14 = 0;
    if (beam->traces_D8++ < 5) {
        float distance = 0.0f;

        if (func_01F4E0(25.0f, &distance, contact, &beam->origin_5C, &beam->direction_B4, 0x828, 0, 0))
            beam->length_B0 = distance;
        beam->traces_D8 = 0;
    }
    Copy(&line.start, &beam->origin_5C);
    Scale(&line.delta, beam->length_B0, &beam->direction_B4);
    Add(&line.end, &line.start, &line.delta);
    count = func_15E060(actors, settings->search_2C, object, &line.start, &line.end);
    for (i = 0; i < count; i++)
        actors[i]->class_40->hit_20(actors[i], 1, 1, &line.start, &line.delta, object, 0.25f);
    player = &D_00221EC0;
    Copy4(&target, &player->position_30);
    target.y += 0.6f;
    if (func_1112F0(&beam->origin_5C, &beam->direction_B4, &target, beam->length_B0, 0.25f)) {
        if (func_0383B8(DamageAmount(), 1, 1, &beam->origin_5C, &beam->direction_B4, object) == 4)
            ShortenBeam(beam, &offset);
    }
    if (player->flags_960 & 0x40000000000)
        return;
    func_018B30(&target);
    target.y += 0.6f;
    if (func_1112F0(&beam->origin_5C, &beam->direction_B4, &target, beam->length_B0, 0.25f)) {
        if (func_018CB0(1, 1, &beam->origin_5C, &beam->direction_B4, object, DamageAmount(), 0.0f) == 4)
            ShortenBeam(beam, &offset);
    }
}
