/* RAC5 role
 * Symbol: func_1DB250
 * Name: SnapToSurface
 * Kind: inferred
 * Subsystem: Level 01 / Surface movement
 * Confidence: medium
 * Behavior: Offsets an object's position by a vector and by 0.3 times the
 *   normal stored at 0xC of the first record, then sweeps 0.6 units against
 *   that normal. On an accepted contact it sets the field at 0x40 to 1 and
 *   uses the contact normal, or to 0 and uses the fixed vector D_0022CB88 when
 *   the contact normal's y is at least 0.7. It then realigns both records,
 *   moves the object to the contact point, stores two contact words and
 *   returns 1; otherwise it clears the first output word and returns 0.
 * Evidence: func_0213A0 is the mesh contact query that fills the distance
 *   and contact record; func_1DA8D0 rebuilds two bases from a vector. The
 *   classes of the two records and the meaning of the contact words are
 *   unknown.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x1DB250; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x1DB250 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 normal;
    unsigned short flags;
    char pad0E[2];
    int w10;
    int w14;
} Contact;

extern Vec3 D_0022CB88;
extern int func_0213A0(float distance, float *output, Contact *contact, const Vec3 *origin, const Vec3 *direction, unsigned int filter_mask, unsigned int filter_value, unsigned int reject_flags);
extern void func_1DA8D0(char *first, char *second, const Vec3 *vector);

static __inline__ void Add3(Vec3 *d, Vec3 *a, Vec3 *b)
{
    d->x = a->x + b->x;
    d->y = a->y + b->y;
    d->z = a->z + b->z;
}

static __inline__ void Mad3(Vec3 *d, Vec3 *v, float s)
{
    d->x += v->x * s;
    d->y += v->y * s;
    d->z += v->z * s;
}

static __inline__ void Neg3(Vec3 *d, Vec3 *v)
{
    d->x = -v->x;
    d->y = -v->y;
    d->z = -v->z;
}

static __inline__ void Mad3b(Vec3 *d, Vec3 *a, Vec3 *v, float s)
{
    d->x = a->x + v->x * s;
    d->y = a->y + v->y * s;
    d->z = a->z + v->z * s;
}

static __inline__ int Land(char *a, char *b, const Vec3 *n, Vec3 *start, Vec3 *dir, float *t, Contact *hit, int *out)
{
    func_1DA8D0(a, b, n);
    Mad3b((Vec3 *)(b + 0x30), start, dir, *t);
    if (out != 0) {
        out[0] = hit->w14;
        out[1] = hit->w10;
    }
    return 1;
}

int func_1DB250(char *a, char *b, Vec3 *off, int unused, int *out)
{
    Vec3 start;
    Vec3 dir;
    Contact hit;
    float t;

    Add3(&start, (Vec3 *)(b + 0x30), off);
    Mad3(&start, (Vec3 *)(a + 0xC), 0.3f);
    Neg3(&dir, (Vec3 *)(a + 0xC));
    if (func_0213A0(0.6f, &t, &hit, &start, &dir, 0x838, 0, 0) != 0 && (((unsigned char)hit.flags ^ 1) & 1) != 0) {
        if ((hit.flags & 4) != 0) {
            *(int *)(a + 0x40) = 1;
            return Land(a, b, &hit.normal, &start, &dir, &t, &hit, out);
        }
        if (hit.normal.y >= 0.7f) {
            *(int *)(a + 0x40) = 0;
            return Land(a, b, &D_0022CB88, &start, &dir, &t, &hit, out);
        }
    }
    if (out != 0) {
        out[0] = 0;
    }
    return 0;
}
