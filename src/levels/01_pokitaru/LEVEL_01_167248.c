/* RAC5 role
 * Symbol: func_167248
 * Name: UpdateDropshipPath
 * Kind: descriptive
 * Subsystem: Dropship / Path movement
 * Confidence: high
 * Behavior: Moves a dropship along its waypoints. When the guide point is
 *   near the current waypoint it runs the event of that waypoint, which either
 *   stops the ship or fires an object at a stored place, and goes on to the
 *   next one; at the end it starts again or reports that the path is finished.
 *   Then it moves the guide point ahead of the ship, sets the heading toward
 *   it, turns and banks the ship and moves it, slower near a stopping place.
 * Evidence: func_1669B8 turns the ship toward the heading with damped
 *   springs, func_166870 moves it along its forward axis, func_07C558 creates
 *   the fired object by the name in D_00220088 and func_1683F8 stores its
 *   target. Which level event uses the path is not known.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x167248; one complete USA placement
 */

/* LEVEL_01.REL:0x167248 */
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
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct {
    float type;
    Vec3 target;
} Event;

typedef struct {
    Vec3 position;
    Event *event;
} Waypoint;

typedef struct {
    char pad00[4];
    Waypoint *waypoints;
    char pad08[0xC];
    unsigned short count;
    unsigned char kind;
} Path;

typedef struct {
    char pad00[0x40];
    Vec3 heading;
    char pad4C[0x24];
    Vec3 guide;
    char pad7C[4];
    Vec3 muzzle;
    char pad8C[0x30];
    unsigned char waypoint;
} Movement;

typedef struct {
    Matrix matrix;
    char pad40[5];
    unsigned char state;
    char pad46[0xE];
    Movement *movement;
} Dropship;

typedef struct Object Object;

typedef struct {
    char pad00[0x24];
    unsigned int id;
    char pad28[0x1C];
} Entry;

typedef struct {
    char pad00[0x34];
    Entry *entries;
    unsigned int count;
} EntryTable;

extern EntryTable *D_00206D90;
extern const Vec4 D_00217E88;
extern char D_00220088[];

extern float sqrtf(float x);
extern Object *func_07C558(Entry *entry, unsigned int key, Matrix *matrix, int slot);
extern void func_07CB58(Dropship *ship, float time, unsigned int index);
extern unsigned int func_10F448(const char *name);
extern void func_126100(Vec4 *out, const Matrix *matrix, const Vec4 *in);
extern void func_166870(Dropship *ship, Vec4 *direction, float speed);
extern void func_1669B8(Dropship *ship, float bank);
extern void func_1683F8(Object *object, const Vec4 *target);

static __inline__ float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void SubtractFrom(Vec3 *out, const Vec3 *b)
{
    out->x -= b->x;
    out->y -= b->y;
    out->z -= b->z;
}

static __inline__ void Subtract(Vec3 *out, const Vec3 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddTo(Vec3 *out, const Vec3 *b)
{
    out->x += b->x;
    out->y += b->y;
    out->z += b->z;
}

static __inline__ void SetLength(Vec3 *v, float length)
{
    float squared = Dot(v, v);
    float scale;

    if (squared < 2.3841858e-07f)
        return;
    scale = length / sqrtf(squared);
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void Scale(Vec3 *v, float s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static __inline__ void Normalize(Vec3 *v)
{
    float squared = Dot(v, v);

    if (squared < 2.3841858e-07f)
        return;
    Scale(v, 1.0f / sqrtf(squared));
}

static __inline__ void Cross(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Copy(Vec4 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Set(Vec4 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ Entry *FindEntry(unsigned int id)
{
    EntryTable *table = D_00206D90;
    unsigned int i;

    for (i = 0; i < table->count; i++) {
        if (table->entries[i].id == id)
            return &table->entries[i];
    }
    return 0;
}

static __inline__ Object *Create(unsigned int id, unsigned int key, Matrix *matrix)
{
    Entry *entry = FindEntry(id);

    if (entry == 0)
        return 0;
    return func_07C558(entry, key, matrix, 0xFF);
}

int func_167248(Dropship *ship, Path *path, float speed, float bank, int loop)
{
    Movement *movement = ship->movement;
    Waypoint *waypoints = path->waypoints;
    Vec3 delta;
    float factor;
    float squared;

    delta.x = waypoints[movement->waypoint].position.x;
    delta.y = waypoints[movement->waypoint].position.y;
    delta.z = waypoints[movement->waypoint].position.z;
    SubtractFrom(&delta, &movement->guide);
    if (Dot(&delta, &delta) < 0.6f) {
        if (waypoints[movement->waypoint].event != 0) {
            Subtract(&delta, &movement->guide, &ship->matrix.position);
            squared = Dot(&delta, &delta);
            if (waypoints[movement->waypoint].event->type == 0.0f) {
                if (squared < 8.0f) {
                    ship->state = 2;
                    func_07CB58(ship, 0.0f, 1);
                    return 1;
                }
            } else if (waypoints[movement->waypoint].event->type == 1.0f) {
                if (squared < 8.0f) {
                    if (path->kind == 4) {
                        Vec4 target;
                        Matrix matrix;
                        Object *object;
                        const Event *event;

                        target.w = 1.0f;
                        event = waypoints[movement->waypoint].event;
                        Set(&target, event->target.x, event->target.y, event->target.z);
                        Subtract((Vec3 *)&matrix.forward, (Vec3 *)&target, &ship->matrix.position);
                        SetLength((Vec3 *)&matrix.forward, 1.0f);
                        Cross(&matrix.right, &D_00217E88, &matrix.forward);
                        Cross(&matrix.up, &matrix.forward, &matrix.right);
                        Copy(&matrix.position, &movement->muzzle);
                        matrix.position.w = 1.0f;
                        func_126100(&matrix.position, &ship->matrix, &matrix.position);
                        object = Create(func_10F448(D_00220088), func_10F448(D_00220088), &matrix);
                        if (object != 0)
                            func_1683F8(object, &target);
                    }
                    movement->waypoint++;
                }
            }
        } else {
            movement->waypoint++;
        }
        if (movement->waypoint == path->count) {
            if (loop) {
                movement->waypoint = 0;
                movement->guide.x = path->waypoints[0].position.x;
                movement->guide.y = path->waypoints[0].position.y;
                movement->guide.z = path->waypoints[0].position.z;
            } else {
                movement->waypoint--;
                Subtract(&delta, &movement->guide, &ship->matrix.position);
                if (Dot(&delta, &delta) < 8.0f)
                    return 0;
            }
        }
    }

    factor = 1.0f;
    if (path->waypoints[movement->waypoint].event != 0 && path->waypoints[movement->waypoint].event->type == 0.0f) {
        Vec3 distance;

        distance.x = path->waypoints[movement->waypoint].position.x;
        distance.y = path->waypoints[movement->waypoint].position.y;
        distance.z = path->waypoints[movement->waypoint].position.z;
        SubtractFrom(&distance, (Vec3 *)&ship->matrix.position);
        squared = Dot(&distance, &distance);
        if (squared <= 400.0f)
            factor = 0.2f;
    }
    Subtract(&movement->heading, &movement->guide, &ship->matrix.position);
    if (Dot(&movement->heading, &movement->heading) < 81.0f) {
        SetLength(&delta, speed * 2.0f);
        AddTo(&movement->guide, &delta);
    }
    Subtract(&movement->heading, &movement->guide, &ship->matrix.position);
    Normalize(&movement->heading);
    func_1669B8(ship, bank);
    func_166870(ship, &ship->matrix.forward, speed * factor);
    return 1;
}
