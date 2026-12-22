/* RAC5 role
 * Symbol: func_046DE8
 * Name: TryStartWallContact
 * Kind: inferred
 * Subsystem: Hero / Movement states
 * Confidence: medium
 * Behavior: Returns 0 unless a movement flag is set and an accepted button
 *   bit is held, the accepted set being wider in settings mode 2. It probes
 *   0.75 units along a stored direction at two heights and requires a hit
 *   without two surface bits, a nearly horizontal normal, an object facing
 *   within about 30 degrees of the wall, and the same normal at both heights.
 *   It then stores the wall normal, the contact point and the object's
 *   position, sets state 0x3A and returns 1.
 * Evidence: func_01F4E0 is the accepted mesh contact query with a distance,
 *   a contact record and a surface filter. The facing test compares the
 *   object's third axis row with the normal against -0.866. The name of state
 *   0x3A is unknown.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x046DE8; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x046DE8 */
typedef struct {
    float normal[3];
    unsigned short surface;
    unsigned short pad0E;
    const void *object;
    int hit_kind;
} Contact;

typedef struct {
    char pad00[0x18];
    unsigned int buttons;
} Input;

typedef struct {
    char pad00[0x20];
    float ahead[4];
    float pos[4];
    char pad40[0xC0 - 0x40];
    Input input;
    char padDC[0x102 - 0xDC];
    short state;
    char pad104[0x174 - 0x104];
    float wall_normal[4];
    float wall_point[4];
    float start[4];
    char pad1A4[0x200 - 0x1A4];
    float probe[3];
    char pad20C[0x960 - 0x20C];
    unsigned long long flags;
} Obj;

typedef struct {
    char pad00[0x24];
    int mode;
} Settings;

extern Settings *D_001E2EAC;
extern float fabsf(float x);
extern int func_01F4E0(float *output, Contact *contact, const float *origin, const float *direction, float distance,
                       unsigned int filter_mask, unsigned int filter_value, unsigned int reject_flags);

static __inline__ float DotXZ(float *a, float *b)
{
    return a[0] * b[0] + a[2] * b[2];
}

static __inline__ void Copy3(float *d, float *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
}

static __inline__ void Copy4(float *d, float *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
}

static __inline__ void Scale3(float *d, float *s, float k)
{
    d[0] = k * s[0];
    d[1] = k * s[1];
    d[2] = k * s[2];
}

static __inline__ void Add3(float *d, float *s)
{
    d[0] += s[0];
    d[1] += s[1];
    d[2] += s[2];
}

int func_046DE8(Obj *o)
{
    Contact hit;
    float from[4];
    float dir[4];
    float t;
    Input *in = &o->input;

    if (!(o->flags & 0x200000000000ULL))
        return 0;
    if (D_001E2EAC->mode == 2) {
        if (!(in->buttons & 0x4100))
            return 0;
    } else {
        if (!(in->buttons & 0x4000))
            return 0;
    }
    Copy3(from, o->pos);
    from[1] += 0.75f;
    Copy3(dir, o->probe);
    if (!func_01F4E0(&t, &hit, from, dir, 0.75f, 0x838, 0, 0))
        return 0;
    if (hit.surface & 1)
        return 0;
    if (hit.surface & 0x80)
        return 0;
    if (fabsf(hit.normal[1]) > 0.03f)
        return 0;
    Copy3(o->wall_normal, hit.normal);
    if (DotXZ(o->wall_normal, o->ahead) > -0.866f)
        return 0;
    from[1] -= 0.75f;
    if (!func_01F4E0(&t, &hit, from, dir, 0.75f, 0x838, 0, 0))
        return 0;
    if (fabsf(hit.normal[0] - o->wall_normal[0]) > 0.001f)
        return 0;
    if (fabsf(hit.normal[1] - o->wall_normal[1]) > 0.001f)
        return 0;
    if (fabsf(hit.normal[2] - o->wall_normal[2]) > 0.001f)
        return 0;
    Scale3(o->wall_point, dir, t);
    Add3(o->wall_point, from);
    Copy4(o->start, o->pos);
    o->state = 0x3A;
    return 1;
}
