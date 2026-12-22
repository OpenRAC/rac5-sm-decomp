/* RAC5 role
 * Symbol: func_1AAE68
 * Name: PickPlayerWatchState
 * Kind: descriptive
 * Subsystem: Actors / State selection
 * Confidence: medium
 * Behavior: Returns the next behavior state of an actor that watches the
 *   player. State 10 when func_1E2ED0 fails; when the player is more than 4.9
 *   units away in the ground plane the player position is stored as the
 *   destination and 17 is returned; between 4.5 and 4.9 units, facing the
 *   player and with func_016500 true, a probe to the player returns 18.
 *   Otherwise the shared movement helper decides between 20, 21 and 22.
 * Evidence: func_019968 returns the player position and func_019910 fills a
 *   position; the flag bit 8 of the actor's own shape record is set during the
 *   probe func_026618 so that the probe skips it. The meaning of the state
 *   numbers is inferred only from the distances.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x1AAE68; one complete USA placement
 */

/* LEVEL_10.REL:0x1AAE68 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[8];
    unsigned short flags_08;
    char pad_0A[6];
} Entry;

typedef struct {
    char pad_00[0x64];
    Entry *entries_64;
} Pool;

typedef struct {
    char pad_00[0x30];
    Vec3 pos_30;
} Target;

typedef struct {
    unsigned short id_00;
    unsigned char pad_02;
    unsigned char list_03;
    char pad_04[0x61];
    unsigned char b_65;
    char pad_66[2];
    Target *target_68;
} Data;

typedef struct {
    char pad_00[4];
    Data d_04;
} State;

typedef struct {
    float x_00;
    float z_04;
    char pad_08[0x28];
    int w_30;
} Info;

typedef struct {
    char pad_00[0x20];
    Vec3 dir_20;
    char pad_2C[4];
    Vec3 pos_30;
    char pad_3C[0x18];
    Info *info_54;
    State *state_58;
} Obj;

extern Pool D_00238AF8[];

extern int func_1E2ED0(Obj *o);
extern char *func_019968(void);
extern int func_016500(Vec3 *p);
extern void func_019910(float *a0);
extern int func_026618(float *obj, float *p);
extern int func_031470(void *a, void *b, int c, int d, float f, float g, int e);
extern float sqrtf(float x);

static __inline__ void Flat2(float *out, const Vec3 *a, const Vec3 *b)
{
    out[0] = a->x - b->x;
    out[1] = a->z - b->z;
}

static __inline__ float Normalize2(float *v)
{
    float squared = v[0] * v[0] + v[1] * v[1];
    float one = 1.0f;
    float length;

    if (squared < 2.384185791015625e-07f) {
        return 0.0f;
    }
    length = sqrtf(squared);
    squared = one / length;
    v[0] = squared * v[0];
    v[1] = squared * v[1];
    return length;
}

static __inline__ void SetBit(Data *d)
{
    if (d->id_00 != 0xFFFF) {
        Entry *entry = D_00238AF8[d->list_03].entries_64 + d->id_00;
        entry->flags_08 |= 8;
    }
}

static __inline__ void ClearBit(Data *d)
{
    if (d->id_00 != 0xFFFF) {
        Entry *entry = D_00238AF8[d->list_03].entries_64 + d->id_00;
        entry->flags_08 &= 0xFFF7;
    }
}

static __inline__ unsigned char Probe(Data *d, Vec3 *v, float *p)
{
    int r;

    SetBit(d);
    r = func_026618(&v->x, p);
    ClearBit(d);
    return r;
}

int func_1AAE68(Obj *o)
{
    Info *info = o->info_54;
    State *state = o->state_58;
    Vec3 *player;
    Vec3 *from;
    float length;
    float dir[2];
    float buf[3];
    int r;

    if (func_1E2ED0(o) == 0) {
        return 10;
    }
    Flat2(dir, (Vec3 *)func_019968(), &o->pos_30);
    length = Normalize2(dir);
    if (length > 4.9f) {
        player = (Vec3 *)func_019968();
        info->x_00 = player->x;
        info->z_04 = player->z;
        return 0x11;
    }
    if (length >= 4.5f && dir[0] * o->dir_20.x + dir[1] * o->dir_20.z >= 0.99f && func_016500(&o->pos_30) != 0) {
        from = &state->d_04.target_68->pos_30;
        func_019910(buf);
        buf[1] = from->y;
        if (Probe(&state->d_04, from, buf)) {
            return 0x12;
        }
    }
    r = func_031470(info, o, info->w_30, state->d_04.b_65, 0.9f, 1.85f, 0);
    if (r == 0) {
        return 0x14;
    }
    if (r == 2) {
        return 0x15;
    }
    return 0x16;
}
