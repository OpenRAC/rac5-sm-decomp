/* RAC5 role
 * Symbol: func_118648
 * Name: DrawPlayerRadar
 * Kind: descriptive
 * Subsystem: HUD / Radar
 * Confidence: medium
 * Behavior: Draws the radar of one player into the given area. It takes the
 *   horizontal position of the player as the center, builds an upright matrix
 *   from the flattened front row of the view matrix D_001ECD40, marks the
 *   player when the slot at +0xF4 is not zero, marks every other player that
 *   passes a set of visibility tests, and marks the queued objects that are
 *   active and have an icon. Does nothing when the player is null.
 * Evidence: func_105430 derives the other two axes from the front row in
 *   D_002DFEA0, func_118898 receives the center, a player and the area, and
 *   func_118938 the center, an object position, an icon, a color, two sizes
 *   and the area for each of the D_002E00C0 records in D_002DFEE0. That the
 *   target is a radar is inferred from these arguments; the meaning of the
 *   single player flags is not established.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x118648; one complete USA placement
 */

/* LEVEL_16.REL:0x118648 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, z;
} Vec2;

typedef struct {
    Vec3 right;
    float pad0C;
    Vec3 up;
    float pad1C;
    Vec3 front;
    float pad2C;
} Matrix;

typedef struct {
    char pad00[0x64];
    int flags;
} Vehicle;

typedef struct {
    char pad00[0x30];
    Vec3 position;
    char pad3C[0xF4 - 0x3C];
    int slot;
    char padF8[0x59C - 0xF8];
    Vehicle *vehicle;
} Player;

typedef struct {
    char pad00[0x30];
    Vec3 position;
    char pad3C[0x64 - 0x3C];
    int flags;
} Object;

typedef struct {
    Object *object;
    unsigned int icon;
    unsigned int color;
    int width;
    int height;
} Mark;

extern Matrix D_001ECD40;
extern Matrix D_002DFEA0;
extern const Vec3 D_001CCD68;
extern Mark D_002DFEE0[];
extern unsigned int D_002E00C0;
extern float sqrtf(float x);
extern void func_105430(Vec3 *right, Vec3 *up, Vec3 *front);
extern void func_118898(char *position, char *player, char *area);
extern void *func_112CE8(int index);
extern int func_0383A8(Player *player);
extern int func_114718(int player);
extern void func_118938(float *position, float *point, int icon, int color, int width, int height, int *area);

static __inline__ void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void Scale(Vec3 *d, const Vec3 *s, float scale)
{
    d->x = scale * s->x;
    d->y = scale * s->y;
    d->z = scale * s->z;
}

static __inline__ float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void SetFlat(Vec3 *v, float x, float z)
{
    v->x = x;
    v->z = z;
}

static __inline__ void Normalize(Vec3 *d, const Vec3 *s, const Vec3 *fallback)
{
    float length = Dot(s, s);

    if (length < 2.384185791015625e-07f) {
        Copy(d, fallback);
    } else {
        Scale(d, s, 1.0f / Sqrt(length));
    }
}

static __inline__ void SetAxes(Matrix *m, Vec3 *front)
{
    func_105430(&m->right, &m->up, front);
    Copy(&m->front, front);
}

static __inline__ void SetHeading(const Matrix *view)
{
    if (view != 0) {
        Matrix *m = &D_002DFEA0;

        m->front.y = 0.0f;
        SetFlat(&m->front, view->front.x, view->front.z);
        Normalize(&m->front, &m->front, &D_001CCD68);
        SetAxes(m, &m->front);
    }
}

void func_118648(Player *player, int *area)
{
    Vec2 center;
    unsigned int i;
    Player *other;

    if (player == 0) {
        return;
    }
    center.x = player->position.x;
    center.z = player->position.z;
    SetHeading(&D_001ECD40);
    if (player->slot != 0) {
        func_118898((char *)&center, (char *)player, (char *)area);
    }
    for (i = 0; i < 2; i++) {
        other = func_112CE8(i);
        if (other != 0 && other != player && !func_0383A8(other) && other->vehicle != 0
            && !(other->vehicle->flags & 8) && !func_114718((int)other)) {
            func_118898((char *)&center, (char *)other, (char *)area);
        }
    }
    for (i = 0; i < D_002E00C0; i++) {
        Mark *mark = &D_002DFEE0[i];
        Object *object = mark->object;

        if (object != 0 && (object->flags & 1) && mark->icon != 0xFFFFFFFF) {
            func_118938(&center.x, &object->position.x, mark->icon, mark->color, mark->width, mark->height, area);
        }
    }
}
