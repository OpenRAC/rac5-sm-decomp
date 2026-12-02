typedef struct Object Object;
typedef struct RenderContext RenderContext;
typedef struct Segment Segment;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 xyz;
    float w;
} Vec4;

typedef struct {
    char pad_00[0x90];
    unsigned int texture;
    char pad_94[0x30];
    unsigned short segment_texture;
} EffectAssets;

struct Segment {
    void (*update)(Segment *);
    unsigned int pad_04;
    unsigned int color;
    Vec3 start;
    float start_width;
    unsigned int end_color;
    Vec3 end;
    float end_width;
    int lifetime;
    Vec3 displacement;
    const Vec3 *origin;
    Vec3 velocity;
    Object *owner;
    unsigned char color_step;
};

extern EffectAssets D_0024E5C0;
extern unsigned int D_001A58C4;

extern void *clear_memory(void *, int, unsigned int) __asm__("memset");
extern int rand(void);
extern float cosf(float);
extern float sqrtf(float);
extern RenderContext *func_0897F0(unsigned int, int);
extern void func_08AC48(RenderContext *, const Vec4 *, unsigned int, unsigned int,
                        int, float, float);
extern Segment *func_084650(int, int, unsigned short, int);
extern void func_1893D0(Segment *);

static inline void random_direction(Vec3 *direction)
{
    float angle;
    float cosine;
    float sine;
    float radius;

    direction->z = (float)rand() * 9.313225746154785e-10f - 1.0f;
    angle = (float)rand() * 2.925836239953128e-9f - 3.1415927410125732f;
    cosine = cosf(angle);
    sine = sqrtf(1.0f - cosine * cosine);
    if (angle < 0.0f) {
        sine = -sine;
    }
    radius = sqrtf(1.0f - direction->z * direction->z);
    direction->x = cosine * radius;
    direction->y = sine * radius;
}

void func_188E70(Object *object, const Vec3 *origin)
{
    Vec4 start;
    Vec4 end;
    unsigned int texture;
    unsigned int view;
    unsigned int index;

    clear_memory(&start, 0, sizeof(start));
    start.w = 1.0f;
    clear_memory(&end, 0, sizeof(end));
    end.w = 1.0f;
    start.xyz = *origin;
    texture = (D_0024E5C0.texture << 16) | 0x580074C4;
    D_001A58C4 = ~0u;
    for (view = 0; view < 2; view++) {
        if (D_001A58C4 & (1u << view)) {
            RenderContext *context = func_0897F0(view, 0);
            func_08AC48(context, &start, texture, 0xFFFF5500, 0, 1.0f, 1.0f);
        }
    }

    for (index = 0; index < 3; index++) {
        Segment *segment;
        unsigned int shade;
        float length;

        random_direction(&end.xyz);
        length = (float)rand() * 4.656612873077393e-10f * 1.3f + 0.7f;
        end.xyz.x = start.xyz.x + end.xyz.x * length;
        end.xyz.y = start.xyz.y + end.xyz.y * length;
        end.xyz.z = start.xyz.z + end.xyz.z * length;
        segment = func_084650(0, 1, D_0024E5C0.segment_texture, 0);
        if (!segment) {
            return;
        }

        segment->color = 0xFF000000;
        shade = (unsigned int)(rand() % 255) & 0xFFu;
        segment->update = func_1893D0;
        segment->start_width = 0.1f;
        segment->end_width = 0.1f;
        segment->end_color = shade + (shade << 8) + (shade << 16);
        segment->start = start.xyz;
        segment->end = end.xyz;
        segment->lifetime = 10;
        segment->owner = object;
        segment->origin = origin;
        random_direction(&segment->velocity);
        length = (float)rand() * 4.656612873077393e-10f * 0.4f + 0.0f;
        segment->velocity.x *= length;
        segment->velocity.y *= length;
        segment->velocity.z *= length;
        segment->start.x += segment->velocity.x;
        segment->start.y += segment->velocity.y;
        segment->start.z += segment->velocity.z;
        segment->displacement.x = end.xyz.x - start.xyz.x;
        segment->displacement.y = end.xyz.y - start.xyz.y;
        segment->displacement.z = end.xyz.z - start.xyz.z;
        segment->color_step = (unsigned char)(rand() % 14 + 0xEA);
    }
}

/* USA LEVEL_18 links 1324 of 1376 bytes with gnu-ee-trial-divpad.
   328 differing words, first at +0x0.
   Recover the direction helper's stack lifetimes and the view mask loop. Use
   the one-view analogues as read-only controls for RNG ordering and keep the
   named RNG and square-root imports. */
