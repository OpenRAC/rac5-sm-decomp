/* RAC5 role
 * Symbol: func_128AA8
 * Name: UpdateShieldSparks
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Vertex callback of a spark group around a center. Every living
 *   spark loses some life, is pulled to or pushed from the center, moves and
 *   is slowed by the drag; a dead one is replaced by the last spark of its
 *   block. Sparks in front of the camera and inside the clip range are written
 *   as square sprites of two vertices, with a color and alpha computed from
 *   the remaining life and a part of the texture chosen by the frame bits. The
 *   number of vertices is returned.
 * Evidence: LEVEL_15:0x1296D0 registers this function as the callback of a
 *   particle type with records of 0x28 bytes. A function with the same motion
 *   and color code in OpenRAC/rac-sac-decomp is named
 *   GCSSHIELD_SparkUpdateAndTesselate; there the sprite is drawn by a call.
 *   func_0EA3E0 multiplies the transform of the group by the projection of the
 *   camera.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x128AA8, LEVEL_21.REL + 0x128AA8; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x128AA8 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float m[4][4];
} Matrix;

typedef struct {
    Matrix projection;
    char pad40[0x80];
    float offsetX, offsetY, offsetZ;
    float clipX, clipY;
    float scaleX, scaleY;
} Camera;

typedef struct {
    const Camera *camera;
    unsigned short width;
    unsigned short height;
} Context;

typedef struct {
    char pad00[0x44];
    float alpha1;
    float alpha2;
    float alpha3;
    float blue;
    float blueSlope;
    float green;
    float greenSlope;
    float red;
    float redSlope;
} Config;

typedef struct {
    float life;
    float lifeStep;
    Vec3 position;
    Vec3 velocity;
    float size;
    unsigned int frame;
} Spark;

typedef struct Group {
    struct Group *previous;
    struct Group *next;
    Spark *sparks;
    unsigned short first;
    unsigned short count;
    char pad10[4];
    const Config *config;
    Vec3 center;
    float pull;
    float drag;
    const Matrix *transform;
} Group;

typedef struct {
    float u, v, q;
    unsigned int pad0C;
    float r, g, b, a;
    float x, y, z, w;
} Vertex;

extern void func_0EA3E0(Matrix *out, const Matrix *transform, const Matrix *projection);
extern float sqrtf(float x);

#define RED(color) ((float)((color) & 0xFF) * 0.5f)
#define GREEN(color) ((float)(((color) & 0xFF00) >> 8) * 0.5f)
#define BLUE(color) ((float)(((color) & 0xFF0000) >> 16) * 0.5f)
#define ALPHA(color) ((float)(((color) & 0xFF000000) >> 24) * 0.5f)

static __inline__ void SetVec3(Vec3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void SetPosition(Vertex *vertex, float x, float y, float z)
{
    vertex->x = x;
    vertex->y = y;
    vertex->z = z;
    vertex->w = 1.0f;
}

static __inline__ int Saturate(int value, int limit)
{
    return value > limit ? 0xFF : value;
}

int func_128AA8(Vertex *vertices, int capacity, Group *group, const Context *context)
{
    Vertex *out = vertices;
    Vertex *outEnd = out + capacity;
    const Config *config = group->config;
    float pull = -group->pull;
    float drag = group->drag;
    float alpha1 = config->alpha1;
    float alpha2 = config->alpha2;
    float alpha3 = config->alpha3;
    float blue = config->blue;
    float blueSlope = config->blueSlope;
    float green = config->green;
    float greenSlope = config->greenSlope;
    float red = config->red;
    float redSlope = config->redSlope;
    float centerX = group->center.x;
    float centerY = group->center.y;
    float centerZ = group->center.z;
    unsigned int mask = context->width | (context->width >> 1) | (context->height << 16) | (context->height << 15);
    const Camera *camera = context->camera;
    float offsetX = camera->offsetX;
    float offsetY = camera->offsetY;
    float offsetZ = camera->offsetZ;
    float clipX = camera->clipX;
    float clipY = camera->clipY;
    float scaleX = camera->scaleX;
    float scaleY = camera->scaleY;
    float m00, m01, m02, m03, m10, m11, m12, m13, m20, m21, m22, m23, m30, m31, m32, m33;
    Matrix m;
    Group *block;

    func_0EA3E0(&m, group->transform, &camera->projection);
    m00 = m.m[0][0];
    m01 = m.m[0][1];
    m02 = m.m[0][2];
    m03 = m.m[0][3];
    m10 = m.m[1][0];
    m11 = m.m[1][1];
    m12 = m.m[1][2];
    m13 = m.m[1][3];
    m20 = m.m[2][0];
    m21 = m.m[2][1];
    m22 = m.m[2][2];
    m23 = m.m[2][3];
    m30 = m.m[3][0];
    m31 = m.m[3][1];
    m32 = m.m[3][2];
    m33 = m.m[3][3];
    for (block = group->next; block != group; block = block->next) {
        Spark *p;
        Spark *end;

        if (block->count * 2 > outEnd - out) {
            block->count = (outEnd - out) / 2;
            if (block->count == 0)
                continue;
        }
        p = block->sparks + block->first;
        end = p + block->count;
        do {
            float life = p->life;

            if (life < 0.0f) {
                end--;
                *p = *end;
            } else {
                float oldX = p->position.x;
                float oldY = p->position.y;
                float oldZ = p->position.z;
                float vx = p->velocity.x;
                float vy = p->velocity.y;
                float vz = p->velocity.z;
                float dx = oldX - centerX;
                float dy = oldY - centerY;
                float dz = oldZ - centerZ;
                float distSq = dx * dx + dy * dy + dz * dz;
                float x, y, z, size;
                int left, top, right, bottom, depth;

                p->life = life - p->lifeStep;
                if (distSq > 2.384185791015625e-07f) {
                    float length = sqrtf(distSq);
                    float inverse = 1.0f / length;
                    float scale = pull * inverse;

                    vx += dx * scale;
                    vy += dy * scale;
                    vz += dz * scale;
                }
                x = oldX + vx;
                y = oldY + vy;
                z = oldZ + vz;
                SetVec3(&p->position, x, y, z);
                SetVec3(&p->velocity, vx * drag, vy * drag, vz * drag);
                size = p->size;
                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 8 bytes longer */
                    float sx = x * m00 + y * m10 + z * m20 + m30;
                    float sy = x * m01 + y * m11 + z * m21 + m31;
                    float sz = x * m02 + y * m12 + z * m22 + m32;
                    float w = x * m03 + y * m13 + z * m23 + m33;
                    float inverse, scale, screenX, screenY, screenZ, halfWidth, halfHeight, overX, overY;

                    if (w < size)
                        goto next;
                    inverse = 1.0f / w;
                    screenX = sx * inverse;
                    screenY = sy * inverse;
                    screenZ = sz * inverse;
                    scale = size * inverse;
                    halfWidth = scaleX * scale;
                    halfHeight = scaleY * scale;
                    left = offsetX + screenX - halfWidth;
                    top = offsetY + screenY - halfHeight;
                    right = offsetX + screenX + halfWidth;
                    bottom = offsetY + screenY + halfHeight;
                    depth = offsetZ + screenZ;
                    overX = __builtin_fabsf(screenX) - halfWidth;
                    overY = __builtin_fabsf(screenY) - halfHeight;
                    if (overX > clipX || overY > clipY)
                        goto next;
                } while (0);
                {
                    float life2 = life * life;
                    float life3 = life2 * life;
                    int a = alpha1 * life + alpha2 * life2 + alpha3 * life3;
                    int r = red + life * redSlope;
                    int g = green + life * greenSlope;
                    int b = blue + life * blueSlope;
                    unsigned int color;
                    unsigned int corner0 = p->frame & mask;
                    unsigned int corner1 = (p->frame >> 2) & mask;

                    a = Saturate(a, 0xFE);
                    color = (a << 24) | (r << 16) | (g << 8) | b;
                    do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 72 of 641 words differ */
                        out->u = corner0 & 0xFFFF;
                        out->v = (corner0 >> 16) & 0xFFFF;
                        SetPosition(out, (float)left, (float)top, (float)depth);
                        out->r = RED(color);
                        out->g = GREEN(color);
                        out->b = BLUE(color);
                        out->a = ALPHA(color);
                        do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 9 of 641 words differ */
                            Vertex *second = out + 1;

                            second->u = corner1 & 0xFFFF;
                            second->v = (corner1 >> 16) & 0xFFFF;
                            second->q = 1.0f;
                            second->r = RED(color);
                            second->g = GREEN(color);
                            second->b = BLUE(color);
                            second->a = ALPHA(color);
                            SetPosition(second, (float)right, (float)bottom, (float)depth);
                        } while (0);
                    } while (0);
                    out += 2;
                }
            next:
                p++;
            }
        } while (p != end);
        block->count = end - (block->sparks + block->first);
    }
    return out - vertices;
}
