/* RAC5 role
 * Symbol: func_193948
 * Name: BuildFloorDecalVertices
 * Kind: descriptive
 * Subsystem: Effects / Floor decals
 * Confidence: medium
 * Behavior: Writes the vertices of all entries of a particle list into a
 *   buffer. For every entry it sets the height to 0.1 above the entry's
 *   object, or removes the entry by copying the last one over it when the
 *   object has flag 0x20. Each remaining entry gives six vertices, while at
 *   least six fit: a quad of half size 3 in the plane given by two directions,
 *   turned by the entry's cosine and sine, with an invisible first and last
 *   vertex that join the quads into one strip. It stores the new entry count
 *   in each group and returns the number of vertices written.
 * Evidence: The accepted function at LEVEL_03:0x193D18 registers it as the
 *   draw callback of a particle list with 0x18-byte entries. The positions
 *   follow from the cross products of D_00230D88 and D_00230DA8. The meaning
 *   of the brightness 8.5 and alpha 127.5 comes from their place in the
 *   vertex.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x193948; one complete USA placement
 */

/* LEVEL_03.REL:0x193948 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float s, t, q;
    int pad0C;
    float red, green, blue, alpha;
    float x, y, z, w;
} Vertex;

typedef struct {
    char pad00[0x34];
    float height;
    char pad38[0x2C];
    unsigned int flags;
} Object;

typedef struct {
    float x, y, z;
    float cosine;
    float sine;
    Object *object;
} Shadow;

typedef struct Group {
    int pad00;
    struct Group *next;
    Shadow *shadows;
    unsigned short first;
    unsigned short count;
} Group;

extern Vec3 D_00230D88;
extern Vec3 D_00230DA8;

#define SET_VERTEX(vertex, s_, t_, x_, y_, z_, color, alpha_) \
    do { \
        Vertex *v_ = (vertex); \
        v_->s = (s_); \
        v_->t = (t_); \
        v_->q = 1.0f; \
        v_->red = (color); \
        v_->green = (color); \
        v_->blue = (color); \
        v_->alpha = (alpha_); \
        v_->x = (x_); \
        v_->y = (y_); \
        v_->z = (z_); \
        v_->w = 1.0f; \
    } while (0)

int func_193948(Vertex *buffer, int capacity, Group *head)
{
    Vertex *out = buffer;
    Vertex *limit = buffer + capacity;
    Group *group;
    Group *next;

    for (group = head->next, next = group->next; group != head; group = next, next = group->next) {
        Shadow *shadow = group->shadows + group->first;
        Shadow *end = shadow + group->count;

        do {
            shadow->y = shadow->object->height + 0.1f;
            if (shadow->object->flags & 0x20) {
                end--;
                *shadow = *end;
                continue;
            }
            if (limit - out >= 6) {
                float ux = D_00230D88.x;
                float uy = D_00230D88.y;
                float uz = D_00230D88.z;
                float vx = D_00230DA8.x;
                float vy = D_00230DA8.y;
                float vz = D_00230DA8.z;
                float a = (shadow->cosine + shadow->sine) * 3.0f;
                float b = (shadow->cosine - shadow->sine) * 3.0f;
                float right_x = vy * uz - vz * uy;
                float right_y = vz * ux - vx * uz;
                float right_z = vx * uy - vy * ux;
                float up_x = uy * right_z - uz * right_y;
                float up_y = uz * right_x - ux * right_z;
                float up_z = ux * right_y - uy * right_x;
                float right_ax = a * right_x;
                float right_ay = a * right_y;
                float right_az = a * right_z;
                float right_bx = b * right_x;
                float right_by = b * right_y;
                float right_bz = b * right_z;
                float up_ax = a * up_x;
                float up_ay = a * up_y;
                float up_az = a * up_z;
                float up_bx = b * up_x;
                float up_by = b * up_y;
                float up_bz = b * up_z;
                float x0 = shadow->x - right_ax - up_bx;
                float y0 = shadow->y - right_ay - up_by;
                float z0 = shadow->z - right_az - up_bz;
                float x1 = shadow->x + right_bx - up_ax;
                float y1 = shadow->y + right_by - up_ay;
                float z1 = shadow->z + right_bz - up_az;
                float x2 = shadow->x - right_bx + up_ax;
                float y2 = shadow->y - right_by + up_ay;
                float z2 = shadow->z - right_bz + up_az;
                float x3 = shadow->x + right_ax + up_bx;
                float y3 = shadow->y + right_ay + up_by;
                float z3 = shadow->z + right_az + up_bz;

                SET_VERTEX(out, 0.0f, 0.0f, x0, y0, z0, 0.0f, 0.0f);
                SET_VERTEX(out + 1, 0.0f, 0.0f, x0, y0, z0, 8.5f, 127.5f);
                SET_VERTEX(out + 2, 0.0f, 1.0f, x1, y1, z1, 8.5f, 127.5f);
                SET_VERTEX(out + 3, 1.0f, 0.0f, x2, y2, z2, 8.5f, 127.5f);
                SET_VERTEX(out + 4, 1.0f, 1.0f, x3, y3, z3, 8.5f, 127.5f);
                SET_VERTEX(out + 5, 1.0f, 1.0f, x3, y3, z3, 0.0f, 0.0f);
                out += 6;
            }
            shadow++;
        } while (shadow != end);
        group->count = end - (group->shadows + group->first);
    }
    return out - buffer;
}
