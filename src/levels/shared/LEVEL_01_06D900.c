/* RAC5 role
 * Symbol: func_06D900
 * Name: WriteTubeSegment
 * Kind: descriptive
 * Subsystem: Effects / Tube geometry
 * Confidence: medium
 * Behavior: For each of the five sides it writes the corner on the first
 *   joint and the corner on the second joint into the ten triangles that share
 *   them. A corner has the texture position (side fifth plus offset, ring
 *   value), a color unpacked from four 4-bit fields, and the joint position
 *   plus the side direction times the ring radius. For the first side the
 *   copies in the closing triangles get the texture offset plus one, so the
 *   texture wraps. It returns the address after the tenth triangle.
 * Evidence: The ten records are three vertices of 48 bytes each, and the
 *   indices wrap at ten. The color of both ends comes from the first joint,
 *   while texture value and radius come from each joint's own ring entry.
 *   Which effect draws these tubes is not known from this code.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x06D900, LEVEL_02.REL + 0x072D80,
 *   LEVEL_03.REL + 0x06C288 and 10 more placements of this source; 13 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x06D900 */
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Vertex {
    Vec4 tex;
    Vec4 color;
    Vec4 pos;
} Vertex;

typedef struct Triangle {
    Vertex v[3];
} Triangle;

typedef struct Ring {
    unsigned short color;
    float tex;
    float radius;
} Ring;

typedef struct Joint {
    Vec3 pos;
    char pad0C[0x18];
    Vec3 dirs[5];
    Ring rings[1];
} Joint;

Triangle *func_06D900(Triangle *tris, Joint *a, Joint *b, unsigned char ring, float tex)
{
    unsigned int i;
    Triangle *cur;
    Triangle *last;
    Triangle *prev;
    Triangle *final;
    float u;
    float edge;
    unsigned int lastIndex;
    unsigned int prevIndex;
    float r;
    Vec3 *dirA;
    Vec3 *dirB;
    unsigned int c;
    unsigned int first;

    final = &tris[9];
    for (i = 0; i < 5; i++) {
        first = i * 2;
        lastIndex = first + 9;
        prevIndex = first + 8;
        cur = &tris[first];
        last = &tris[lastIndex % 10];
        prev = &tris[prevIndex % 10];
        u = tex + (float)i / 5.0f;
        dirA = &a->dirs[i];
        dirB = &b->dirs[i];
        cur->v[0].tex.x = u;
        cur->v[0].tex.y = a->rings[ring].tex;
        c = a->rings[ring].color;
        cur->v[0].color.x = (float)(int)(c & 0xF) * 16.0f;
        cur->v[0].color.y = (float)(int)((c >> 4) & 0xF) * 16.0f;
        cur->v[0].color.z = (float)(int)((c >> 8) & 0xF) * 16.0f;
        cur->v[0].color.w = (float)(int)(c >> 12) * 8.0f;
        r = a->rings[ring].radius;
        cur->v[0].pos.x = a->pos.x + dirA->x * r;
        cur->v[0].pos.y = a->pos.y + dirA->y * r;
        cur->v[0].pos.z = a->pos.z + dirA->z * r;
        cur->v[1].tex.x = u;
        cur->v[1].tex.y = b->rings[ring].tex;
        c = a->rings[ring].color;
        cur->v[1].color.x = (float)(int)(c & 0xF) * 16.0f;
        cur->v[1].color.y = (float)(int)((c >> 4) & 0xF) * 16.0f;
        cur->v[1].color.z = (float)(int)((c >> 8) & 0xF) * 16.0f;
        cur->v[1].color.w = (float)(int)(c >> 12) * 8.0f;
        r = b->rings[ring].radius;
        cur->v[1].pos.x = b->pos.x + dirB->x * r;
        cur->v[1].pos.y = b->pos.y + dirB->y * r;
        cur->v[1].pos.z = b->pos.z + dirB->z * r;
        cur[1].v[2] = cur->v[1];
        last->v[0] = cur->v[1];
        last->v[1] = cur->v[0];
        prev->v[2] = cur->v[0];
        if (last == final) {
            edge = tex + 1.0f;
            last->v[0].tex.x = edge;
            last->v[1].tex.x = edge;
            prev->v[2].tex.x = edge;
        }
    }
    return tris + 10;
}
