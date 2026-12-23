/* RAC5 role
 * Symbol: func_230628
 * Name: UpdateDebrisEmitters
 * Kind: descriptive
 * Subsystem: Rendering / Particles
 * Confidence: high
 * Behavior: Advances the falling and spinning particles of every emitter in
 *   a ring. Each particle ages, grows to its final size, falls under its own
 *   gravity, stops on its floor height, slows down and turns; one near a given
 *   centre point takes the given wind direction. Up to 512 visible particles
 *   are sorted by depth and written as strips of six vertices, fading out near
 *   the end of their life. It returns the number of vertices written.
 * Evidence: LEVEL_08_231638 registers this address together with the record
 *   size 0x5C. The function sorts pairs of depth and particle with qsort and
 *   func_230618, moves the position at 0x18 by the velocity at 0x24 and clamps
 *   it to 0x54 plus 0x58. func_01AC70 and func_01ACC0 give the centre and the
 *   direction; whose centre it is was not established.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x230628; one complete USA placement
 */

/* LEVEL_08.REL:0x230628 */
typedef struct {
    float s;
    float t;
    float q;
    float pad0C;
    float r;
    float g;
    float b;
    float a;
    float x;
    float y;
    float z;
    float w;
} Vertex;

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    float age;
    float rate;
    float hold;
    float fade;
    float fadeRate;
    float fadeAge;
    Vec3 position;
    Vec3 velocity;
    unsigned int color;
    float size;
    float shrink;
    float gravity;
    float tilt;
    float cosine;
    float sine;
    float drag;
    float damping;
    float floor;
    float radius;
} Particle;

typedef struct Emitter {
    struct Emitter *previous;
    struct Emitter *next;
    Particle *particles;
    unsigned short first;
    unsigned short count;
} Emitter;

typedef struct {
    float m[4][4];
    char pad40[0x20];
    Vec3 forward;
    float pad6C;
    Vec3 eye;
    char pad7C[0x44];
    float centerX;
    float centerY;
    float centerZ;
    float limitX;
    float limitY;
    float scaleX;
    float scaleY;
} Camera;

typedef struct {
    Camera *camera;
    unsigned short width;
    unsigned short height;
} Sprite;

typedef struct {
    int key;
    Particle *particle;
} SortEntry;

extern float fabsf(float x);
extern float cosf(float x);
extern float sqrtf(float x);
extern void qsort(void *base, unsigned int count, unsigned int size, int (*compare)(const void *, const void *));
extern void func_01AC70(Vec4 *out);
extern float func_01ACC0(Vec4 *out);
extern int func_230618(const void *left, const void *right);
extern unsigned int func_233E00(float value);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float SineFromCosine(float angle, float cosine)
{
    float sine = Sqrt(1.0f - cosine * cosine);

    if (angle < 0.0f)
        sine = -sine;
    return sine;
}

static __inline__ float DistanceSquared(const Vec3 *a, const Vec4 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
}

static __inline__ void CopyXZ(Vec3 *out, const Vec4 *in)
{
    out->x = in->x;
    out->z = in->z;
}

static __inline__ void ScaleXZ(Vec3 *out, float scale)
{
    out->x *= scale;
    out->z *= scale;
}

static __inline__ void Add3(Vec3 *out, const Vec3 *add)
{
    out->x += add->x;
    out->y += add->y;
    out->z += add->z;
}

/* Stores one vertex; colour channels are halved for the renderer. */
#define STORE_VERTEX(out, uv, color, px, py, pz)                     \
    {                                                                \
        Vertex *vertex = (out);                                      \
                                                                     \
        vertex->s = (float)((uv) & 0xFFFF);                          \
        vertex->t = (float)(((uv) >> 16) & 0xFFFF);                  \
        vertex->q = 1.0f;                                            \
        vertex->r = (float)((color) & 0xFF) * 0.5f;                  \
        vertex->g = (float)(((color) & 0xFF00) >> 8) * 0.5f;         \
        vertex->b = (float)(((color) & 0xFF0000) >> 16) * 0.5f;      \
        vertex->a = (float)(((color) & 0xFF000000) >> 24) * 0.5f;    \
        vertex->x = (float)(px);                                     \
        vertex->y = (float)(py);                                     \
        vertex->z = (float)(pz);                                     \
        vertex->w = 1.0f;                                            \
    }

#define SET_VERTEX(out, uv, color, px, py, pz)                       \
    {                                                                \
        Vertex *target = (out);                                      \
                                                                     \
        STORE_VERTEX(target, uv, color, px, py, pz);                 \
    }

#define SET_CORNER(list, index, uv, color, px, py, pz)               \
    do {                                                             \
        Vertex *corner = &(list)[index];                             \
                                                                     \
        SET_VERTEX(corner, uv, color, px, py, pz);                   \
    } while (0)

/* A strip of four corners closed by a transparent vertex on each side. */
#define SET_SPRITE(list, color, z)                                   \
    do { /* FAKEMATCH: the do { } while (0) of this macro, which is used once, only steers the compiler; without it 132 of 1028 words differ */ \
        SET_CORNER(list, 0, 0, 0, x0, y0, z);                        \
        SET_CORNER(list, 1, 0, color, x0, y0, z);                    \
        SET_CORNER(list, 2, uv01, color, x1, y1, z);                 \
        SET_CORNER(list, 3, uv10, color, x2, y2, z);                 \
        SET_CORNER(list, 4, uv11, color, x3, y3, z);                 \
        SET_CORNER(list, 5, uv11, 0, x3, y3, z);                     \
    } while (0)

int func_230628(Vertex *out, int limit, Emitter *list, Sprite *sprite)
{
    SortEntry entries[512];
    Vec4 center;
    Vec4 wind;
    SortEntry *entry = entries;
    SortEntry *last = &entries[512];
    int count;
    int room = limit / 6;
    Vertex *cursor;
    Emitter *emitter;
    float speed;

    center.w = 1.0f;
    func_01AC70(&center);
    center.y += 0.5f;
    speed = func_01ACC0(&wind) * 1.5f;
    wind.x *= speed;
    wind.y *= speed;
    wind.z *= speed;
    {
        Camera *camera = sprite->camera;
        float eyeX = camera->eye.x;
        float eyeY = camera->eye.y;
        float eyeZ = camera->eye.z;
        float forwardX = camera->forward.x;
        float forwardY = camera->forward.y;
        float forwardZ = camera->forward.z;

        for (emitter = list->next; emitter != list; emitter = emitter->next) {
            Particle *begin;
            Particle *end;
            Particle *particle;

            if (room < emitter->count) {
                emitter->count = room;
                if (emitter->count == 0)
                    continue;
            }
            begin = emitter->particles + emitter->first;
            end = begin + emitter->count;
            particle = begin;
            do {
                float age = particle->age;

                particle->age = age - particle->rate;
                if (particle->age <= 0.0f) {
                    if (particle == begin) {
                        begin++;
                    } else {
                        end--;
                        *particle = *end;
                        continue;
                    }
                } else {
                    float angle;
                    float cosine;
                    float sine;
                    float oldCosine;
                    float oldSine;
                    float newCosine;
                    float newSine;
                    float depth;

                    particle->radius = particle->size;
                    if (particle->hold <= age) {
                        particle->radius = particle->shrink + particle->radius;
                    } else if (particle->fade > 0.0f) {
                        particle->radius = particle->size + particle->shrink * particle->fade;
                        particle->fade -= particle->fadeRate;
                    }
                    if (particle->gravity == 0.0f) {
                        float distance = DistanceSquared(&particle->position, &center);
                        float reach = particle->radius + -0.2f;

                        if (distance <= reach * reach)
                            CopyXZ(&particle->velocity, &wind);
                    }
                    ScaleXZ(&particle->velocity, particle->drag);
                    particle->velocity.y -= particle->gravity;
                    Add3(&particle->position, &particle->velocity);
                    if (particle->velocity.y < 0.0f) {
                        float ground = particle->floor + particle->radius;

                        if (particle->position.y < ground) {
                            particle->position.y = ground;
                            particle->velocity.y = 0.0f;
                            particle->gravity = 0.0f;
                        }
                    }
                    angle = particle->tilt * particle->damping;
                    particle->tilt = angle;
                    {
                        float x = particle->position.x;
                        float y = particle->position.y;
                        float z = particle->position.z;

                        cosine = cosf(angle);
                        sine = SineFromCosine(angle, cosine);
                        depth = (x - eyeX) * forwardX + (y - eyeY) * forwardY + (z - eyeZ) * forwardZ;
                    }
                    oldCosine = particle->cosine;
                    oldSine = particle->sine;
                    newCosine = cosine * oldCosine - sine * oldSine;
                    newSine = cosine * oldSine + sine * oldCosine;
                    particle->cosine = newCosine;
                    particle->sine = newSine;
                    if (depth > 0.1f && entry != last) {
                        entry->particle = particle;
                        entry->key = (int)(depth * 10000.0f);
                        entry++;
                        room--;
                    }
                }
                particle++;
            } while (particle != end);
            emitter->count = end - begin;
            emitter->first = begin - emitter->particles;
        }
    }
    count = entry - entries;
    qsort(entries, count, sizeof(SortEntry), func_230618);
    {
        unsigned int uv10 = sprite->width;
        unsigned int uv01 = sprite->height << 16;
        unsigned int uv11 = uv10 | uv01;
        Camera *camera = sprite->camera;
        float centerX = camera->centerX;
        float centerY = camera->centerY;
        float centerZ = camera->centerZ;
        float limitX = camera->limitX;
        float limitY = camera->limitY;
        float scaleX = camera->scaleX;
        float scaleY = camera->scaleY;
        float m00 = camera->m[0][0];
        float m01 = camera->m[0][1];
        float m02 = camera->m[0][2];
        float m03 = camera->m[0][3];
        float m10 = camera->m[1][0];
        float m11 = camera->m[1][1];
        float m12 = camera->m[1][2];
        float m13 = camera->m[1][3];
        float m20 = camera->m[2][0];
        float m21 = camera->m[2][1];
        float m22 = camera->m[2][2];
        float m23 = camera->m[2][3];
        float m30 = camera->m[3][0];
        float m31 = camera->m[3][1];
        float m32 = camera->m[3][2];
        float m33 = camera->m[3][3];
        SortEntry *stop = entries + count;
        SortEntry *sorted;

        cursor = out;
        for (sorted = entries; sorted != stop; sorted++) {
            Particle *particle = sorted->particle;
            float size = particle->radius;
            float cosine = particle->cosine;
            float sine = particle->sine;
            float px = particle->position.x;
            float py = particle->position.y;
            float pz = particle->position.z;
            float x;
            float y;
            float z;
            float w;
            float inverse;
            float scale;
            float viewX;
            float viewY;
            float viewZ;
            float width;
            float height;
            float cosineWidth;
            float sineWidth;
            float sineHeight;
            float cosineHeight;
            float extentX;
            float extentY;
            float screenX;
            float screenY;
            float screenZ;
            int x0;
            int y0;
            int x1;
            int y1;
            int x2;
            int y2;
            int x3;
            int y3;
            int depth;
            unsigned int color;

            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 8 bytes longer */
                x = px * m00 + py * m10 + pz * m20 + m30;
                y = px * m01 + py * m11 + pz * m21 + m31;
                z = px * m02 + py * m12 + pz * m22 + m32;
                w = px * m03 + py * m13 + pz * m23 + m33;
                if (w < size)
                    goto next;
                inverse = 1.0f / w;
                scale = size * inverse;
                viewX = x * inverse;
                viewY = y * inverse;
                viewZ = z * inverse;
                width = scaleX * scale;
                height = scaleY * scale;
                cosineWidth = cosine * width;
                sineWidth = sine * width;
                sineHeight = sine * height;
                cosineHeight = cosine * height;
                screenX = centerX + viewX;
                screenY = centerY + viewY;
                screenZ = centerZ + viewZ;
                extentX = fabsf(viewX) - fabsf(cosineWidth) - fabsf(sineWidth);
                extentY = fabsf(viewY) - fabsf(sineHeight) - fabsf(cosineHeight);
                x0 = (int)(screenX - cosineWidth - sineWidth);
                y0 = (int)(screenY - sineHeight + cosineHeight);
                x1 = (int)(screenX - cosineWidth + sineWidth);
                y1 = (int)(screenY - sineHeight - cosineHeight);
                x2 = (int)(screenX + cosineWidth - sineWidth);
                y2 = (int)(screenY + sineHeight + cosineHeight);
                x3 = (int)(screenX + cosineWidth + sineWidth);
                y3 = (int)(screenY + sineHeight - cosineHeight);
                depth = (int)screenZ;
                if (extentX > limitX)
                    goto next;
                if (extentY > limitY)
                    goto next;
            } while (0);
            color = particle->color;
            if (particle->age < particle->fadeAge)
                color = (color & 0xFFFFFF) | (func_233E00((float)((color >> 24) & 0xFF) * particle->age / particle->fadeAge) << 24);
            SET_SPRITE(cursor, color, depth);
            cursor += 6;
        next:;
        }
    }
    return cursor - out;
}
