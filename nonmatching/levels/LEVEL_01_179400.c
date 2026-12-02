/* USA LEVEL_01.REL:0x179400. Projects sprite points and submits vertex pairs.
 * Pinned/gnu-ee-trial links 2,180 of 2,240 bytes at this placement, with
 * the first differing word at +0x04. The named sqrtf call is eight bytes
 * early. Reopen with verified draw bindings for LEVEL_02 and LEVEL_08 and
 * a compiler control for the saved projection values and FP spill layout.
 */
typedef struct {
    float x, y, z, w;
} SpritePoint;

typedef struct {
    char pad00[4];
    SpritePoint *points;
    char pad08[0xC];
    unsigned short count;
} SpritePath;

typedef struct {
    char pad00[4];
    float size;
    float offset;
    SpritePath *path;
} SpriteEntry;

typedef struct {
    char pad00[0x54];
    SpriteEntry *entry;
    char pad58[0x10];
    unsigned int colour;
    char pad6C[0x14];
} SpriteObject;

typedef struct {
    char pad00[0xC];
    SpriteObject *objects;
    char pad10[0x20];
    unsigned int count;
} SpriteList;

typedef struct {
    float m[16];
} Matrix;

typedef struct {
    Matrix transform;
    char pad40[0x30];
    SpritePoint eye;
    char pad80[0x40];
    float screenX, screenY, screenDepth;
    float clipX, clipY;
    float scaleX, scaleY;
} DrawContext;

typedef struct {
    float u, v, q;
    unsigned int pad0C;
    float red, green, blue, alpha;
    float x, y, z, w;
} Vertex;

typedef struct {
    Vertex first, second;
} SpritePacket;

extern unsigned int D_00395EC8;
extern unsigned int D_001F6474;
extern unsigned int D_002109A4;
extern unsigned int D_00210978[];
extern unsigned int D_0029C608[];
extern unsigned int D_0029C610[];
extern unsigned int D_0029C628[];
extern unsigned int D_0029C630[];
extern int D_0029C638[];
extern SpriteList *D_002079E4;
extern void func_099350(unsigned int *, unsigned int *, unsigned int);
extern int func_098970(int, int, int, int, int, int, unsigned int);
extern float sqrtf(float);

static __inline__ void set_colour(Vertex *vertex, unsigned int colour)
{
    vertex->red = (float)(colour & 0xFFu) * 0.5f;
    vertex->green = (float)((colour & 0xFF00u) >> 8) * 0.5f;
    vertex->blue = (float)((colour & 0xFF0000u) >> 16) * 0.5f;
    vertex->alpha = (float)(colour >> 24) * 0.5f;
}

void func_179400(DrawContext *context)
{
    unsigned int u, v, uv;
    unsigned int pass;
    float m00, m01, m02, m03;
    float m10, m11, m12, m13;
    float m20, m21, m22, m23;
    float m30, m31, m32, m33;
    float screenX, screenY, screenDepth, clipX, clipY, scaleX, scaleY;
    SpritePacket *start, *packet;
    int available, written;
    SpriteObject *object, *end;

    func_099350(&u, &v, (D_00395EC8 >> 16) & 0x7FFu);
    uv = u | (v << 16);
    m00 = context->transform.m[0];
    m01 = context->transform.m[1];
    m02 = context->transform.m[2];
    m03 = context->transform.m[3];
    m10 = context->transform.m[4];
    m11 = context->transform.m[5];
    m12 = context->transform.m[6];
    m13 = context->transform.m[7];
    m20 = context->transform.m[8];
    m21 = context->transform.m[9];
    m22 = context->transform.m[10];
    m23 = context->transform.m[11];
    m30 = context->transform.m[12];
    m31 = context->transform.m[13];
    m32 = context->transform.m[14];
    m33 = context->transform.m[15];
    screenX = context->screenX;
    screenY = context->screenY;
    screenDepth = context->screenDepth;
    clipX = context->clipX;
    clipY = context->clipY;
    scaleX = context->scaleX;
    scaleY = context->scaleY;

    for (pass = 0; pass < 1; ++pass) {
        if (D_001F6474 & (1u << pass)) {
            unsigned int cursor = D_0029C608[pass];
            unsigned int mask = D_002109A4 - 1u;
            unsigned int aligned = (cursor + mask) & ~mask;

            D_0029C608[pass] = aligned;
            D_0029C610[pass] -= aligned - cursor;
        }
    }
    start = (SpritePacket *)D_0029C608[0];
    available = (D_0029C610[0] >> 1) / D_00210978[1];
    if (!available)
        return;

    packet = start;
    object = D_002079E4->objects;
    end = object + D_002079E4->count;
    for (; object != end; ++object) {
        SpriteEntry *entry = object->entry;
        SpritePath *path = entry->path;
        float size = entry->size;
        float offset = entry->offset;
        unsigned int colour = object->colour;
        unsigned int i;

        for (i = 0; i < path->count; ++i) {
            SpritePoint *point = &path->points[i];
            float dx = context->eye.x - point->x;
            float dy = context->eye.y - point->y;
            float dz = context->eye.z - point->z;
            float distanceSquared = dx * dx + dy * dy + dz * dz;
            float shift, x, y, z, depth, reciprocal, relativeX, relativeY, projectedSize;
            float halfWidth, halfHeight, centerX, centerY, centerZ;
            int x0, y0, x1, y1, zBoth;

            if (distanceSquared > 16384.0f)
                continue;
            shift = offset / sqrtf(distanceSquared);
            x = dx * shift + point->x;
            y = dy * shift + point->y;
            z = dz * shift + point->z;
            depth = x * m03 + y * m13 + z * m23 + m33;
            if (depth < size)
                continue;

            reciprocal = 1.0f / depth;
            relativeX = (x * m00 + y * m10 + z * m20 + m30) * reciprocal;
            relativeY = (x * m01 + y * m11 + z * m21 + m31) * reciprocal;
            projectedSize = size * reciprocal;
            halfWidth = scaleX * projectedSize;
            halfHeight = scaleY * projectedSize;
            centerX = screenX + relativeX;
            centerY = screenY + relativeY;
            centerZ = screenDepth + (x * m02 + y * m12 + z * m22 + m32) * reciprocal;
            x0 = (int)(centerX - halfWidth);
            y0 = (int)(centerY - halfHeight);
            x1 = (int)(centerX + halfWidth);
            y1 = (int)(centerY + halfHeight);
            zBoth = (int)centerZ;

            if (clipX < __builtin_fabsf(relativeX) - halfWidth ||
                clipY < __builtin_fabsf(relativeY) - halfHeight)
                continue;

            packet->first.u = 0.0f;
            packet->first.v = 0.0f;
            packet->first.x = (float)x0;
            packet->first.y = (float)y0;
            packet->first.z = (float)zBoth;
            packet->first.w = 1.0f;
            set_colour(&packet->first, colour);
            packet->second.u = (float)(uv & 0xFFFFu);
            packet->second.v = (float)(uv >> 16);
            packet->second.q = 1.0f;
            set_colour(&packet->second, colour);
            packet->second.x = (float)x1;
            packet->second.y = (float)y1;
            packet->second.z = (float)zBoth;
            packet->second.w = 1.0f;
            ++packet;
            if (--available <= 0)
                goto submit;
        }
    }

submit:
    written = packet - start;
    if (written) {
        unsigned int key = D_00395EC8;
        unsigned int stride = D_00210978[(key >> 2) & 15u];

        for (pass = 0; pass < 1; ++pass) {
            if (D_001F6474 & (1u << pass)) {
                unsigned int cursor = D_0029C608[pass];
                unsigned int bytes = written * stride;

                D_0029C628[pass] = 0;
                D_0029C630[pass] = 0;
                D_0029C638[pass] = -1;
                D_0029C608[pass] = cursor + bytes;
                D_0029C610[pass] -= bytes;
                func_098970(cursor, written, key, 2, 0, 0, pass);
            }
        }
    }
}
