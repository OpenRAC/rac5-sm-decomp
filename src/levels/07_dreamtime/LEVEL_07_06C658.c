/* RAC5 role
 * Symbol: func_06C658
 * Name: KeepContactAndDrawMarker
 * Kind: inferred
 * Subsystem: Collision / Contact marker
 * Confidence: medium
 * Behavior: Tests a contact record against two surface flags and a height
 *   limit, and copies the contact point to the output when it is accepted.
 *   When the switch D_00208930 is on it places a marker a small distance along
 *   the contact normal, with the helper object enabled only when no point was
 *   kept. Returns 1 when the point was kept and 0 otherwise.
 * Evidence: func_07A560 stores the enabled state in the helper object and
 *   func_07A978 draws at the raised point along the normalized direction. The
 *   multiplayer body of the same shape has the same tests. The meaning of
 *   contact kind 2 and of the two override flags is unknown.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x06C658; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x06C658 */
extern float sqrtf(float x);

typedef struct Info {
    char pad_00[0x24];
    int key;
} Info;

typedef struct Owner {
    char pad_00[0x40];
    Info *info;
} Owner;

typedef struct Contact {
    float x;
    float y;
    float z;
    union {
        unsigned short h;
        unsigned char b;
    } fl;
    char pad_0E[2];
    Owner *owner;
    int kind;
} Contact;

typedef struct Surface {
    char pad_00[0x18];
    float level;
    char pad_1C[8];
    unsigned char flag_24;
    unsigned char flag_25;
} Surface;

extern unsigned char D_00208930;
extern float D_002242A8;

extern void func_07A560(char *object, int enabled);
extern void func_07A978(float t, void *obj, float *pos, float *dir, int mode);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void CopyPoint(float *out, float *p)
{
    out[0] = p[0];
    out[1] = p[1];
    out[2] = p[2];
}

/* A surface response applies when its flags and height limit accept the contact; the point is then kept. */
static __inline__ int KeepPoint(Contact *c, Surface *s, float *p, float *out)
{
    if (c->fl.h & 4) {
        if (s->flag_25) {
            CopyPoint(out, p);
            return 1;
        }
        return 0;
    }
    if (s->flag_24) {
        CopyPoint(out, p);
        return 1;
    }
    if (s->level <= c->y && ((c->fl.b ^ 1) & 1)) {
        CopyPoint(out, p);
        return 1;
    }
    return 0;
}

static __inline__ int TestContact(Contact *c, Surface *s, int key, float *p, float *out)
{
    int kept = 0;

    if (c->kind != 2 || c->owner->info->key != key)
        kept = KeepPoint(c, s, p, out);
    return kept;
}

int func_06C658(int unused, float *p, Contact *c, float *out, void *obj, Surface *s, int key)
{
    int count;
    float v[3];
    float n[3];
    float inv;

    count = 0;
    count += TestContact(c, s, key, p, out);
    if ((D_00208930 ^ 1) != 0) {
        v[0] = p[0] + c->x * 0.01f;
        v[1] = p[1] + c->y * 0.01f;
        v[2] = p[2] + c->z * 0.01f;
        func_07A560(obj, count == 0);
        inv = 1.0f / Sqrt(c->x * c->x + c->y * c->y + c->z * c->z);
        n[0] = inv * c->x;
        n[1] = inv * c->y;
        n[2] = inv * c->z;
        func_07A978(D_002242A8, obj, v, n, 0);
    }
    return count != 0;
}
