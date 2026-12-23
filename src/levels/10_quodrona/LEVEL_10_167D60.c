/* RAC5 role
 * Symbol: func_167D60
 * Name: UpdateSpriteEmitters
 * Kind: descriptive
 * Subsystem: Rendering / Particles
 * Confidence: high
 * Behavior: Walks a ring of particle emitters. Each particle ages by one, is
 *   replaced by the last one when its life is over, and otherwise turns by its
 *   step angle, moves by its velocity and is projected with the camera matrix.
 *   A particle in front of the camera and inside the limits is written as a
 *   strip of six vertices whose colour and size are blended between the start
 *   and end values. The emitter count is reduced when the vertex buffer would
 *   overflow. It returns the number of vertices written.
 * Evidence: The loop compares age with life at 0 and 4 of a 0x40-byte
 *   record, multiplies the position at 8 by a 4 by 4 matrix, rotates a cosine
 *   and sine pair at 0x30 and 0x34, and writes 0x30-byte records with texture
 *   coordinates, colour and position. The caller is not known.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x167D60; one complete USA placement
 */

/* LEVEL_10.REL:0x167D60 */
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
    float age;
    float life;
    Vec3 position;
    Vec3 velocity;
    unsigned int startColor;
    unsigned int endColor;
    float startSize;
    float endSize;
    float cosine;
    float sine;
    float stepCosine;
    float stepSine;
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
    char pad40[0x80];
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

extern float fabsf(float x);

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
    do { /* FAKEMATCH: the do { } while (0) of this macro, which is used once, only steers the compiler; without it 171 of 915 words differ */ \
        SET_CORNER(list, 0, 0, 0, x0, y0, z);                        \
        SET_CORNER(list, 1, 0, color, x0, y0, z);                    \
        SET_CORNER(list, 2, uv01, color, x1, y1, z);                 \
        SET_CORNER(list, 3, uv10, color, x2, y2, z);                 \
        SET_CORNER(list, 4, uv11, color, x3, y3, z);                 \
        SET_CORNER(list, 5, uv11, 0, x3, y3, z);                     \
    } while (0)

int func_167D60(Vertex *out, int limit, Emitter *list, Sprite *sprite)
{
    Vertex *cursor = out;
    Vertex *last = out + limit;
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
    Emitter *emitter;

    for (emitter = list->next; emitter != list; emitter = emitter->next) {
        int room = last - cursor;
        Particle *particle;
        Particle *end;

        if (room < emitter->count * 6) {
            emitter->count = room / 6;
            if (emitter->count == 0)
                continue;
        }
        particle = emitter->particles + emitter->first;
        end = particle + emitter->count;
        do {
            particle->age += 1.0f;
            if (particle->age >= particle->life) {
                end--;
                *particle = *end;
            } else {
                float ratio = particle->age / particle->life;
                float oldCosine = particle->cosine;
                float oldSine = particle->sine;
                float stepSine = particle->stepSine;
                float stepCosine = particle->stepCosine;
                float cosine = stepCosine * oldCosine - stepSine * oldSine;
                float sine = stepCosine * oldSine + stepSine * oldCosine;
                float size = ratio * (particle->endSize - particle->startSize) + particle->startSize;

                particle->cosine = cosine;
                particle->sine = sine;
                particle->position.x += particle->velocity.x;
                particle->position.y += particle->velocity.y;
                particle->position.z += particle->velocity.z;
                {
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
                    int x0;
                    int y0;
                    int x1;
                    int y1;
                    int x2;
                    int y2;
                    int x3;
                    int y3;
                    int depth;
                    unsigned int startColor;
                    unsigned int endColor;
                    float rest;
                    int red;
                    int green;
                    int blue;
                    int alpha;
                    unsigned int color;

                    do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 16 bytes longer */
                        x = particle->position.x * m00 + particle->position.y * m10 + particle->position.z * m20 + m30;
                        y = particle->position.x * m01 + particle->position.y * m11 + particle->position.z * m21 + m31;
                        z = particle->position.x * m02 + particle->position.y * m12 + particle->position.z * m22 + m32;
                        w = particle->position.x * m03 + particle->position.y * m13 + particle->position.z * m23 + m33;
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
                        extentX = fabsf(viewX) - fabsf(cosineWidth) - fabsf(sineWidth);
                        extentY = fabsf(viewY) - fabsf(sineHeight) - fabsf(cosineHeight);
                        screenX = centerX + viewX;
                        screenY = centerY + viewY;
                        x0 = (int)(screenX - cosineWidth - sineWidth);
                        y0 = (int)(screenY - sineHeight + cosineHeight);
                        x1 = (int)(screenX - cosineWidth + sineWidth);
                        y1 = (int)(screenY - sineHeight - cosineHeight);
                        x2 = (int)(screenX + cosineWidth - sineWidth);
                        y2 = (int)(screenY + sineHeight + cosineHeight);
                        x3 = (int)(screenX + cosineWidth + sineWidth);
                        y3 = (int)(screenY + sineHeight - cosineHeight);
                        depth = (int)(centerZ + viewZ);
                        if (extentX > limitX)
                            goto next;
                        if (extentY > limitY)
                            goto next;
                    } while (0);
                    startColor = particle->startColor;
                    endColor = particle->endColor;
                    rest = 1.0f - ratio;
                    red = (int)((float)(startColor & 0xFF) * rest + (float)(endColor & 0xFF) * ratio);
                    green = (int)((float)((startColor >> 8) & 0xFF) * rest + (float)((endColor >> 8) & 0xFF) * ratio);
                    blue = (int)((float)((startColor >> 16) & 0xFF) * rest + (float)((endColor >> 16) & 0xFF) * ratio);
                    alpha = (int)((float)((startColor >> 24) & 0xFF) * rest + (float)((endColor >> 24) & 0xFF) * ratio);
                    color = (alpha << 24) | (blue << 16) | (green << 8) | red;
                    SET_SPRITE(cursor, color, depth);
                    cursor += 6;
                }
            next:
                particle++;
            }
        } while (particle != end);
        emitter->count = end - (emitter->particles + emitter->first);
    }
    return cursor - out;
}
