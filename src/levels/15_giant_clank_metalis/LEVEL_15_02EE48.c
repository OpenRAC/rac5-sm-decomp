/* RAC5 role
 * Symbol: func_02EE48
 * Name: PLAYER_Damage
 * Kind: descriptive
 * Subsystem: Player / Damage
 * Confidence: high
 * Behavior: Ignores the hit when the player cannot be hurt or is still
 *   invincible, lets a filter callback change or answer it, and forwards it to
 *   a mounted object. Otherwise it takes the damage, reduced by the absorbed
 *   part, from the health. At zero health it chooses the death state and
 *   returns 3. Else it starts the invincibility time, stores a unit knock-back
 *   direction taken from the hit direction or the point of impact, mirrored
 *   when a cheat record says so, picks the reaction for the current state and
 *   returns 2.
 * Evidence: The argument list equals the damage handler of the actor classes
 *   (damage, element, hit class, point, direction, source), the field at 0x96C
 *   is reduced by the damage and clamped at zero, func_13FF70 converts a time
 *   to frames, and the callees at 06AB98, 0544E0, 0638D0, 056D68 and 053650
 *   set the hurt reaction of one state each. That D_0017D2C0 belongs to a
 *   cheat or mirror option is an assumption.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x02EE48; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_15.REL:0x02EE48 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Actor Actor;
typedef struct Player Player;

typedef struct {
    unsigned char pad_00[0x20];
    int (*damage)(Actor *actor, float damage, int element, int hit_class, const Vec3 *point, const Vec3 *direction, Actor *source);
    unsigned int id;
} ActorClass;

struct Actor {
    unsigned char pad_00[0x40];
    ActorClass *actor_class;
    unsigned char pad_44[0x20];
    unsigned int flags;
};

struct Player {
    unsigned char pad_000[0x30];
    Vec3 position;
    unsigned char pad_03C[0xC4];
    short state;
    short next_state;
    int field_104;
    short substate;
    short next_substate;
    unsigned char pad_10C[0x5C];
    int field_168;
    unsigned char pad_16C[0x430];
    Actor *object;
    unsigned char pad_5A0[0x34];
    Actor *mount;
    unsigned char pad_5D8[0x388];
    long flags;
    int field_968;
    float health;
    int field_970;
    Vec3 knock_direction;
    int field_980;
    int invincible_time;
    int field_988;
    float shake;
    unsigned char knock_type;
    unsigned char pad_991[0x107];
    float field_A98;
    unsigned char pad_A9C[0x550];
    int (*filter)(Player *player, float *damage, int *element, int *hit_class, const Vec3 *point, const Vec3 *direction, Actor *source);
};

extern unsigned char D_00149269;
extern float D_001493A4;
extern unsigned char D_001790B4;
extern char D_0017D2C0[];

extern float sqrtf(float x);
extern void func_022370(void);
extern void func_022118(void);
extern float func_000550(void);
extern void func_0F4EB0(void);
extern int func_13FF70(float frames);
extern int func_02E170(void *record);
extern void func_05BB78(Player *player, int mode);
extern void func_05BCD0(Player *player);
extern void func_02FCD8(Player *player, int state);
extern void func_045770(Player *player);
extern void func_054B60(Player *player);
extern void func_047FF8(Player *player);
extern void func_0448E0(Player *player);
extern void func_0312D0(Player *player);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void Copy(Vec3 *out, const Vec3 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static inline void Negate(Vec3 *out, const Vec3 *a)
{
    out->x = -a->x;
    out->y = -a->y;
    out->z = -a->z;
}

static inline void Sub(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline void Normalize(Vec3 *v)
{
    float length_sq = Dot(v, v);
    float inverse;

    if (length_sq < 2.3841857910156e-07f)
        return;
    inverse = 1.0f / Sqrt(length_sq);
    v->x *= inverse;
    v->y *= inverse;
    v->z *= inverse;
}

static inline unsigned char IsMirrored(void)
{
    return func_02E170(D_0017D2C0);
}

int func_02EE48(Player *player, float damage, int element, int hit_class, const Vec3 *point, const Vec3 *direction, Actor *source)
{
    float absorbed;
    int kind;

    if (!(player->flags & 0x800000000000L) || player->invincible_time != 0)
        return 0;
    if (player->state >= 0x29 && player->state <= 0x32)
        return 1;
    if (player->filter != 0) {
        int result = player->filter(player, &damage, &element, &hit_class, point, direction, source);

        if (~result != 0)
            return result;
    }
    func_022370();
    if (player->mount != 0) {
        player->mount->actor_class->damage(player->mount, damage, element, hit_class, point, direction, source);
        return 1;
    }
    if (hit_class == 0)
        player->shake = 0.0f;
    else
        player->shake = 0.05f;
    absorbed = 0.0f;
    if (player->object != 0 && player->object->actor_class != 0 && player->object->actor_class->id == 0x36919224)
        absorbed = func_000550();
    if (D_00149269 != 0)
        ((void (*)(float damage, float absorbed))func_0F4EB0)(damage, absorbed);
    damage *= 1.0f - absorbed;
    player->health -= damage;
    if (player->health < 0.0f)
        player->health = 0.0f;
    D_001790B4 = 1;
    if (player->health == 0.0f) {
        if (player->state != 0x37) {
            if (player->state == 0x23)
                func_05BB78(player, 0);
            if (player->state != 0x21) {
                if (element == 3 || element == 0xC)
                    func_02FCD8(player, 0x2B);
                else
                    player->next_state = 0x2A;
            } else {
                player->next_substate = player->substate = 10;
            }
            func_022118();
            if (player->object != 0)
                player->object->flags |= 8;
        }
        return 3;
    }
    player->invincible_time = func_13FF70(D_001493A4 * 0.016667f * 60.0f);
    if (element == 1) {
        if (IsMirrored())
            Negate(&player->knock_direction, direction);
        else
            Copy(&player->knock_direction, direction);
        Normalize(&player->knock_direction);
        player->knock_type = 0;
    }
    if (element == 0 || element == 0xD) {
        if (IsMirrored())
            Sub(&player->knock_direction, point, &player->position);
        else
            Sub(&player->knock_direction, &player->position, point);
        Normalize(&player->knock_direction);
        player->knock_type = 0;
    }
    if (element == 2) {
        if (IsMirrored())
            Sub(&player->knock_direction, point, &player->position);
        else
            Sub(&player->knock_direction, &player->position, point);
        Normalize(&player->knock_direction);
        player->knock_type = 1;
    }
    kind = element;
    if (kind == 0xA) {
        player->health = 0.0f;
        func_02FCD8(player, 0x29);
        return 3;
    }
    if (player->state == 0x23) {
        func_05BCD0(player);
        return 2;
    }
    if (player->state == 0x1F) {
        func_045770(player);
        return 2;
    }
    if (player->state == 0x21) {
        func_054B60(player);
        return 2;
    }
    if (player->state == 0x37) {
        func_047FF8(player);
        return 2;
    }
    if (player->state == 0x1B || player->field_A98 != 0.0f) {
        func_0448E0(player);
        return 2;
    }
    if (kind == 3 || kind == 0xC) {
        player->next_state = 0x42;
    } else if (player->field_168 != 0) {
        player->next_state = 0x15;
    } else if (kind == 9) {
        player->next_state = 0x44;
        Copy(&player->knock_direction, direction);
        Normalize(&player->knock_direction);
    } else if (hit_class != 0) {
        player->next_state = 0x14;
    }
    func_0312D0(player);
    return 2;
}
