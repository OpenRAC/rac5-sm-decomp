/* RAC5 role
 * Symbol: func_061E68
 * Name: PlaceHeroOnPathPoint
 * Kind: inferred
 * Subsystem: Hero / Path placement
 * Confidence: medium
 * Behavior: Returns without effect for a missing object or path, a negative
 *   index or an empty path. Otherwise it moves the object to the path point
 *   with that index modulo the point count, one unit higher, and copies the
 *   position to the linked object. If requested it lowers the object to the
 *   height reported by func_05ECE8, and if requested it turns the frame and
 *   two stored headings toward the next path point with the vertical part
 *   removed. Finally it copies D_00217E78 into the object at 0x220 and
 *   D_00217E88 into the global triple D_00238F78.
 * Evidence: func_05ECE8 probes the ground below an object and reports the
 *   height, the path has a 16-byte point stride and a 16-bit count, and the
 *   frame is rebuilt with two cross products. That the object is the hero is
 *   inferred from the linked record at 0x59C and is not proved here.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x061E68; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x061E68 */
typedef struct Path {
    char pad00[4];
    float (*points)[4];
    char pad08[0xC];
    unsigned short count;
} Path;

typedef struct Link {
    char pad00[0x30];
    float pos[3];
} Link;

typedef struct Hero {
    float right[4];
    float up[4];
    float forward[4];
    float pos[4];
    char pad40[0x1C0];
    float heading[4];
    float wantedHeading[4];
    float f220[4];
    char pad230[0x36C];
    Link *link;
} Hero;

extern const float D_00217E78[3];
extern const float D_00217E88[3];
extern float D_00238F78[3];

extern float sqrtf(float x);
extern int func_05ECE8(Hero *o, float *out1, float *out2, float eps);

static __inline__ void Copy3(float *out, const float *a)
{
    out[0] = a[0];
    out[1] = a[1];
    out[2] = a[2];
}

static __inline__ void Copy4(float *out, const float *a)
{
    out[0] = a[0];
    out[1] = a[1];
    out[2] = a[2];
    out[3] = a[3];
}

static __inline__ void Sub3(float *out, const float *a, const float *b)
{
    out[0] = a[0] - b[0];
    out[1] = a[1] - b[1];
    out[2] = a[2] - b[2];
}

static __inline__ void Cross3(float *out, const float *a, const float *b)
{
    out[0] = a[1] * b[2] - a[2] * b[1];
    out[1] = a[2] * b[0] - a[0] * b[2];
    out[2] = a[0] * b[1] - a[1] * b[0];
}

static __inline__ void Normalize3(float *v)
{
    float len = v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
    float inv;

    if (len < 2.3841858e-07f)
        return;
    inv = 1.0f / sqrtf(len);
    v[0] = v[0] * inv;
    v[1] = v[1] * inv;
    v[2] = v[2] * inv;
}

void func_061E68(Hero *o, Path *path, int index, int toGround, int turn)
{
    float dir[4];
    float ground;
    int here;
    int next;

    if (o == 0 || path == 0 || index < 0 || path->count == 0)
        return;
    here = index % path->count;
    Copy3(o->pos, path->points[here]);
    o->pos[3] = 1.0f;
    o->pos[1] = o->pos[1] + 1.0f;
    Copy3(o->link->pos, o->pos);
    if (toGround) {
        if (func_05ECE8(o, &ground, 0, 40.0f) != 1)
            o->pos[1] = ground;
    }
    if (turn) {
        next = (here + 1) % path->count;
        Sub3(dir, path->points[next], path->points[here]);
        dir[1] = 0.0f;
        Normalize3(dir);
        Copy4(o->forward, dir);
        Cross3(o->right, D_00217E88, o->forward);
        o->right[3] = 0.0f;
        Normalize3(o->right);
        Cross3(o->up, o->forward, o->right);
        o->up[3] = 0.0f;
        Copy3(o->heading, dir);
        Copy3(o->wantedHeading, dir);
    }
    Copy3(o->f220, D_00217E78);
    Copy3(D_00238F78, D_00217E88);
}
