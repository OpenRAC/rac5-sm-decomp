/* RAC5 role
 * Symbol: func_1591D0
 * Name: UpdateObjectiveMarker
 * Kind: descriptive
 * Subsystem: Multiplayer / Objective marker
 * Confidence: medium
 * Behavior: Updates the objective marker of one player according to the mode
 *   byte of the object. Mode 0 keeps the nearest active entry of one table
 *   slot as the target, with a 5 unit preference for the current target; modes
 *   1, 2 and 3 ask a search function for the entry. The marker is moved to the
 *   entry, or in mode 3 to a point 8 units along its direction, and shown, or
 *   hidden without an entry, and each mode announces its message once.
 * Evidence: func_15C038, func_15AD50 and func_15D158 return the nearest
 *   entry of fixed table slots, func_163538 places the marker, and func_0A1790
 *   and func_0A19F8 test and queue the voice message. Bit 0x10 of the marker
 *   flags is set when no entry exists. The names of the four modes are
 *   unknown.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x1591D0; one complete USA placement
 */

/* LEVEL_19.REL:0x1591D0 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
} Vec2;

typedef struct {
    Vec3 pos;
    char pad_0C[0x28];
    unsigned int flags_34;
    char pad_38[0x18];
} Sub;

typedef struct {
    char pad_00[0x20];
    Vec3 dir_20;
    char pad_2C[4];
    Sub sub_30;
} Ent;

typedef struct {
    char pad_00[0xC];
    Ent *ents_0C;
    char pad_10[0x14];
    unsigned int id_24;
    char pad_28[8];
    unsigned int count_30;
    char pad_34[0x10];
} Slot;

typedef struct {
    char pad_00[0x34];
    Slot *slots_34;
    unsigned int count_38;
} Table;

typedef struct {
    char pad_00[0x64];
    int flags_64;
} Marker;

typedef struct {
    Marker *marker;
    Ent *target;
} State;

typedef struct {
    char pad_00[0x30];
    Vec3 pos_30;
    char pad_3C[0xB8];
    int id_F4;
} Player;

typedef struct {
    char pad_00[0x10];
    int player_10;
} Owner;

typedef struct {
    char pad_00[0x45];
    unsigned char mode_45;
    char pad_46[0xE];
    Owner *owner_54;
    State *state_58;
} Obj;

extern Table *D_001B5A20;
extern Vec2 D_001BEFC8;
extern char D_001D5E68[];
extern char D_001D5E78[];
extern char D_001D5E90[];
extern char D_001D5EA8[];

extern float sqrtf(float x);
extern Player *func_113490(int index);
extern int func_0A1790(int row, int offset);
extern int func_0A19F8(int slot, char *voice, int key, unsigned int time);
extern Ent *func_15C038(Player *o);
extern Ent *func_15AD50(Player *o);
extern Ent *func_15D158(Player *o);
extern void func_163538(Marker *o, Vec3 *base, Vec2 *in, unsigned int arg, unsigned int word);

static __inline__ Slot *findSlot(Table *t, unsigned int id)
{
    unsigned int i;

    for (i = 0; i < t->count_38; i++) {
        if (t->slots_34[i].id_24 == id) {
            return &t->slots_34[i];
        }
    }
    return 0;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void AddScaled(Vec3 *out, Vec3 *a, Vec3 *d, float k)
{
    out->x = a->x + d->x * k;
    out->y = a->y + d->y * k;
    out->z = a->z + d->z * k;
}

void func_1591D0(Obj *obj)
{
    State *st;
    Player *player;
    Slot *slot;
    Ent *e;
    Ent *end;
    Ent *carrier;
    Ent *base;
    Ent *ally;
    Sub *s;
    Vec3 *p;
    Vec3 loc;
    Vec3 d;
    float best;
    float dist;

    st = obj->state_58;
    player = func_113490(obj->owner_54->player_10);
    switch (obj->mode_45) {
    case 0:
        if (st->marker == 0) {
            return;
        }
        if (st->target != 0 && (st->target->sub_30.flags_34 & 0x26) != 0) {
            st->target = 0;
        }
        p = &player->pos_30;
        loc.x = p->x;
        loc.y = p->y;
        loc.z = p->z;
        best = 1.0e37f;
        slot = findSlot(D_001B5A20, 0x9A64B044);
        end = slot->ents_0C + slot->count_30;
        for (e = slot->ents_0C; e != end; e++) {
            s = &e->sub_30;
            if ((s->flags_34 & 0x27) == 1) {
                d.x = loc.x - s->pos.x;
                d.y = loc.y - s->pos.y;
                d.z = loc.z - s->pos.z;
                dist = Sqrt(d.x * d.x + d.z * d.z);
                if (e == st->target) {
                    dist -= 5.0f;
                }
                if (dist < best) {
                    st->target = e;
                    best = dist;
                }
            }
        }
        if (st->target != 0) {
            if (best <= 20.0f) {
                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 37 of 296 words differ */
                    if (func_0A1790(player->id_F4 - 1, -0x6D) == 0) {
                        func_0A19F8(player->id_F4 - 1, D_001D5E68, -0x6D, 0xFFFFFFFF);
                    }
                } while (0);
            }
            D_001BEFC8.x = 1.2f;
            func_163538(st->marker, &st->target->sub_30.pos, &D_001BEFC8, 0xFFFFFFFF, 0xFFFFFFFF);
            st->marker->flags_64 &= ~0x10;
        } else {
            st->marker->flags_64 |= 0x10;
        }
        break;
    case 1:
        if (func_0A1790(player->id_F4 - 1, -0x6E) == 0) {
            func_0A19F8(player->id_F4 - 1, D_001D5E78, -0x6E, 0xFFFFFFFF);
        }
        do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 33 of 296 words differ */
            if (st->marker == 0) {
                return;
            }
            carrier = func_15C038(player);
        } while (0);
        if (carrier != 0) {
            D_001BEFC8.x = 2.0f;
            func_163538(st->marker, &carrier->sub_30.pos, &D_001BEFC8, 0x53, 0xFFFFFFFF);
            st->marker->flags_64 &= ~0x10;
        } else {
            st->marker->flags_64 |= 0x10;
        }
        break;
    case 2:
        if (func_0A1790(player->id_F4 - 1, -0x6F) == 0) {
            func_0A19F8(player->id_F4 - 1, D_001D5E90, -0x6F, 0xFFFFFFFF);
        }

        if (st->marker == 0) {
            return;
        }
        base = func_15AD50(player);

        if (base != 0) {
            D_001BEFC8.x = 2.0f;
            func_163538(st->marker, &base->sub_30.pos, &D_001BEFC8, 0x53, 0xFFFFFFFF);
            st->marker->flags_64 &= ~0x10;
        } else {
            st->marker->flags_64 |= 0x10;
        }
        break;
    case 3:
        if (func_0A1790(player->id_F4 - 1, -0x70) == 0) {
            func_0A19F8(player->id_F4 - 1, D_001D5EA8, -0x70, 0xFFFFFFFF);
        }

        if (st->marker == 0) {
            return;
        }
        ally = func_15D158(player);

        if (ally != 0) {
            AddScaled(&loc, &ally->sub_30.pos, &ally->dir_20, -8.0f);
            D_001BEFC8.x = 2.5f;
            func_163538(st->marker, &loc, &D_001BEFC8, 0x53, 0xFFFFFFFF);
            st->marker->flags_64 &= ~0x10;
        } else {
            st->marker->flags_64 |= 0x10;
        }
        break;
    }
}
