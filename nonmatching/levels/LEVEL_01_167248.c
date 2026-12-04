/* USA LEVEL_01.REL:0x167248, retained C attempt.
 * Advances a Dropship route, handles waypoint markers and computes the next heading.
 * pinned / gnu-ee-trial, -O2 -G0.
 * Linked 1844 of 1984 bytes, 492 differing words, first at +0x0.
 * Reopen with the matrix argument's field lifetimes and the original three sqrtf fallback sites.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    float type;
    Vec3 point;
} Marker;

typedef struct {
    Vec3 position;
    Marker *marker;
} Waypoint;

typedef struct {
    char pad_00[4];
    Waypoint *points;
    char pad_08[0xC];
    unsigned short count;
    unsigned char kind;
} Path;

typedef struct {
    char pad_00[0x40];
    Vec3 heading;
    char pad_4C[0x24];
    Vec3 target;
    char pad_7C[4];
    Vec3 launch_position;
    char pad_8C[0x30];
    unsigned char waypoint;
} Movement;

typedef struct {
    Vec3 right;
    float right_w;
    Vec3 up;
    float up_w;
    Vec3 forward;
    float forward_w;
    Vec3 position;
    float position_w;
} Matrix;

typedef struct {
    Matrix matrix;
    char pad_40[5];
    unsigned char mode;
    char pad_46[0xE];
    Movement *movement;
} Dropship;

typedef struct {
    Vec3 right;
    char pad_0C[4];
    Vec3 up;
    char pad_1C[4];
    Vec3 forward;
    char pad_2C[4];
    Vec4 position;
} SpawnFrame;

typedef struct {
    char pad_00[0x24];
    unsigned int id;
    char pad_28[0x1C];
} Class;

typedef struct {
    char pad_00[0x34];
    Class *classes;
    unsigned int count;
} ClassTable;

extern Vec3 D_00217E88;
extern ClassTable *D_00206D90;
extern const char D_00220088[];
extern float sqrtf(float);
extern void func_07CB58(Dropship *, int);
extern void func_126100(Vec4 *, Matrix *, Vec4 *);
extern unsigned int func_10F448(const char *);
extern Dropship *func_07C558(Class *, unsigned int, void *, int);
extern void func_1683F8(Dropship *, Vec4 *);
extern void func_1669B8(Dropship *, float);
extern void func_166870(Dropship *, Vec3 *, float);

static inline void difference(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline float length_squared(const Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static inline void normalize(Vec3 *v, float norm)
{
    float len = length_squared(v);
    float scale;

    if (!(len < 2.3841858e-07f)) {
        scale = norm / sqrtf(len);
        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

static inline void cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static inline Class *find_class(unsigned int id)
{
    unsigned int i;

    for (i = 0; i < D_00206D90->count; ++i) {
        if (D_00206D90->classes[i].id == id)
            return &D_00206D90->classes[i];
    }
    return 0;
}

static inline void spawn_marker(Dropship *ship, Marker *marker, const Vec3 *origin)
{
    SpawnFrame frame;
    Dropship *spawned;
    Class *class_entry;
    Vec4 point;
    unsigned int id, variant;

    point.x = marker->point.x;
    point.y = marker->point.y;
    point.z = marker->point.z;
    point.w = 1.0f;
    difference(&frame.forward, &marker->point, origin);
    normalize(&frame.forward, 1.0f);
    cross(&frame.right, &D_00217E88, &frame.forward);
    cross(&frame.up, &frame.forward, &frame.right);
    frame.position.x = ship->movement->launch_position.x;
    frame.position.y = ship->movement->launch_position.y;
    frame.position.z = ship->movement->launch_position.z;
    frame.position.w = 1.0f;
    func_126100(&frame.position, &ship->matrix, &frame.position);
    id = func_10F448(D_00220088);
    variant = func_10F448(D_00220088);
    class_entry = find_class(id);
    if (class_entry != 0) {
        spawned = func_07C558(class_entry, variant, &frame, 0xFF);
        if (spawned != 0)
            func_1683F8(spawned, &point);
    }
}

int func_167248(Dropship *ship, Path *path, int repeat, float step, float bank)
{
    Movement *movement = ship->movement;
    Waypoint *waypoints = path->points;
    Vec3 *position = &ship->matrix.position;
    Marker *marker;
    Vec3 delta, distance;
    float speed = 1.0f;

    difference(&delta, &waypoints[movement->waypoint].position, &movement->target);
    if (length_squared(&delta) < 0.6f) {
        marker = waypoints[movement->waypoint].marker;
        if (marker == 0) {
            ++movement->waypoint;
        } else {
            difference(&delta, &movement->target, position);
            if (marker->type == 0.0f) {
                if (length_squared(&delta) < 8.0f) {
                    ship->mode = 2;
                    func_07CB58(ship, 1);
                    return 1;
                }
            } else if (marker->type == 1.0f && length_squared(&delta) < 8.0f) {
                if (path->kind == 4)
                    spawn_marker(ship, marker, position);
                ++movement->waypoint;
            }
        }
        if (movement->waypoint == path->count) {
            if (repeat != 0) {
                movement->waypoint = 0;
                movement->target = path->points[0].position;
            } else {
                --movement->waypoint;
                difference(&delta, &movement->target, position);
                if (length_squared(&delta) < 8.0f)
                    return 0;
            }
        }
    }

    waypoints = path->points;
    marker = waypoints[movement->waypoint].marker;
    if (marker != 0 && marker->type == 0.0f) {
        difference(&distance, &waypoints[movement->waypoint].position, position);
        if (length_squared(&distance) <= 400.0f)
            speed = 0.2f;
    }

    difference(&movement->heading, &movement->target, position);
    if (length_squared(&movement->heading) < 81.0f) {
        normalize(&delta, step + step);
        movement->target.x += delta.x;
        movement->target.y += delta.y;
        movement->target.z += delta.z;
    }
    difference(&movement->heading, &movement->target, position);
    normalize(&movement->heading, 1.0f);
    func_1669B8(ship, bank);
    func_166870(ship, &ship->matrix.forward, step * speed);
    return 1;
}
