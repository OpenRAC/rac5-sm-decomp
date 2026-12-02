/* USA LEVEL_01.REL:0x049C28, 788-byte body.
 * pinned / gnu-ee-trial links 756 bytes.
 * 178 differing words, first at +0x10.
 * Reopen after reconciling the optional status and secondary output
 * pointers, the probe hit record and the zero fifth GPR argument passed to
 * the fallback.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 normal;
    unsigned short flags;
    unsigned short index;
    unsigned char *surface;
    int surface_type;
    char pad18[8];
} ProbeHit;

typedef struct {
    char pad00[0x30];
    Vec3 pos;
    char pad3c[0x2bc];
    float step;
    char pad2fc[0x35];
    unsigned char on_surface;
    char pad332[2];
    unsigned char *surface;
    unsigned char *old_surface;
    float surface_height;
    float floor;
    Vec3 saved_pos;
    ProbeHit hit;
    char pad370[0x5f0];
    unsigned long flags;
} Actor;

typedef struct {
    unsigned int type;
    char pad04[12];
} SurfaceEntry;

extern float D_0022F704;
extern SurfaceEntry *D_00206DA4;
extern char D_0020E3B0[];
extern int func_020570(float limit, float *out, ProbeHit *hit, Vec3 *position,
                       int mask, int option);
extern unsigned int func_10F448(const char *name);
extern int func_049A88(Actor *actor, float *height, float *other,
                       unsigned int flags);

int func_049C28(float max_drop, float scale, Actor *actor, float *height,
                 float *other, int *status, Vec3 *normal)
{
    float offset = scale * actor->step;
    Vec3 query;
    float hit_height;
    float adjusted;
    ProbeHit *hit = &actor->hit;
    SurfaceEntry *material;

    if (offset < 0.05f)
        offset = 0.05f;
    if (actor->surface != 0)
        actor->old_surface = actor->surface;
    actor->surface = 0;
    if (status != 0)
        *status = 4;

    query.x = actor->pos.x;
    query.y = actor->pos.y + offset;
    query.z = actor->pos.z;
    if (!(unsigned char)func_020570(query.y - D_0022F704, &hit_height, hit,
                                     &query, 0x78, 0)) {
        actor->on_surface = 0;
        *height = actor->pos.y;
        if (status == 0)
            return 1;
        *status = func_049A88(actor, height, other, 0);
        if (*status == 2)
            return 1;
        *height -= 100.0f;
        return 0;
    }

    actor->on_surface = 1;
    actor->floor = hit_height - offset;
    actor->saved_pos = actor->pos;
    actor->saved_pos.y -= actor->floor;
    *height = adjusted = query.y - hit_height;
    if (normal != 0) {
        normal->x = hit->normal.x;
        normal->y = hit->normal.y;
        normal->z = hit->normal.z;
    }

    material = &D_00206DA4[hit->index];
    if (material->type == func_10F448(D_0020E3B0))
        actor->flags &= ~0x100000000UL;
    if (hit->flags & 1) {
        if (hit_height - (offset + 0.0f) <= max_drop) {
            *height = query.y - hit_height + 0.0f;
            return 5;
        }
        return 1;
    }
    if (hit->flags & 2)
        return 6;
    if (status != 0) {
        if (hit->flags & 4) {
            *status = 3;
        } else {
            *status = func_049A88(actor, &adjusted, other, hit->flags);
            *height = adjusted;
        }
    }
    if (hit->surface_type == 2) {
        actor->surface = hit->surface;
        actor->surface_height = *(float *)(hit->surface + 0x34);
    }
    if (hit_height - (offset + 0.0f) <= max_drop ||
        (actor->flags & (1UL << 53)) != 0)
        *height = adjusted + 0.0f;
    return 1;
}
