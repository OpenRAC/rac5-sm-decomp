/* RAC5 role
 * Symbol: func_16B758
 * Name: DrawLaserTracerBeam
 * Kind: descriptive
 * Subsystem: Gadgets / Laser Tracer
 * Confidence: high
 * Behavior: Draws the beam of the laser tracer for one frame. It builds the
 *   axes of the beam, scrolls its texture, clips the beam to the view and
 *   draws the layered quads along the visible part. While the beam has
 *   strength it moves the pulse of the glow like a damped spring, draws one
 *   glow where the beam meets the near plane or at its end, a second glow at
 *   the muzzle moved a little towards the camera, and keeps the sound at the
 *   place of the first glow. It also emits particles along the beam at a rate
 *   from the settings and stores the end point.
 * Evidence: LEVEL_01_1848E8.cc draws the laser tracer and calls this
 *   function with the beam record, the settings and the strength of the state.
 *   func_16B508 draws layered quads, func_0F8B00 writes glow quads,
 *   func_168330 updates a positional sound and func_1732B0 emits particles in
 *   a cone. The first, fourth, fifth and sixth arguments are not used here.
 * Scope: SCES_550.19, LEVEL_23.REL + 0x16CA58
 */

/* LEVEL_23.REL:0x16CA58 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

struct Vec3 {
    float x, y, z;
};

struct Vec4 {
    float x, y, z, w;
};

struct Matrix {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
};

struct Basis {
    Vec3 right;
    Vec3 up;
    Vec3 forward;
};

struct Plane {
    float x, y, z, w;
};

struct View {
    char pad_00[0x60];
    Plane planes[5];
};

struct Mesh {
    int vertices;
    int count;
    int unk_08;
};

struct Layer;
struct Shape;
struct Sound;
struct Gadget;
struct RenderContext;

struct Glow {
    char pad_00[0x30];
};

struct GlowSettings {
    char pad_00[0xB0];
};

struct Emitter {
    char pad_00[0x18];
    float length;
};

struct Beam {
    float scroll_u;
    float scroll_v;
    Glow muzzle_glow;
    Glow end_glow;
    float pulse;
    float pulse_speed;
    Sound *sound;
    Basis frame;
    Vec3 muzzle;
    float length;
    Vec3 end;
    char pad_B4[0x30];
    float emit_phase;
    float emit_boost;
    char pad_EC[4];
    Emitter emitter;
};

struct BeamSettings {
    float width_00;
    float length_04;
    Layer *layers;
    int layer_count;
    char pad_10[8];
    float width;
    float speed_u;
    float speed_v;
    float repeat_u;
    float repeat_v;
    unsigned int textures[2];
    char pad_34[4];
    GlowSettings glow;
    float emit_rate;
};

struct Quad {
    char pad_00[0x30];
};

extern "C" {
extern View *D_001C9540[1];
extern unsigned int D_001C2818;
extern Mesh D_00364F5C[2][2];
extern Shape D_001DB770;

extern float floorf(float x);
extern float sqrtf(float x);
extern Matrix *func_0011C8(void);
extern RenderContext *func_08ECB0(unsigned int slot, int alternate);
extern void func_0F7C60(Glow *glow, GlowSettings *settings, int count);
extern Quad *func_0F88E8(int count, int size);
extern void func_0F8980(int count, unsigned int texture);
extern Quad *func_0F8B00(Quad *quads, Glow *glow, GlowSettings *settings, int count, float size, float width, float height, const Vec3 *position, int power, RenderContext *context);
extern void func_10D930(float *start, float *stop, const Vec3 *position, const Vec3 *direction, const View *view, int count, float length, float radius);
extern void func_117DC8(Vec3 *right, Vec3 *up, const Vec3 *forward, const Vec4 *guide, const Vec4 *alternate);
extern void func_118060(Vec3 *right, Vec3 *up, const Vec3 *forward, const Vec3 *guide);
extern void func_168330(Sound **slot, int index, Vec3 *position, float volume);
extern void func_16B508(Mesh *meshes, Layer *layers, int count, const Basis *basis, const Vec3 *position, float width, float length, float u, float v);
extern void func_1732B0(Emitter *emitter, Shape *shape, int wanted, float start, float step);
void func_16B758(Gadget *gadget, Beam *beam, BeamSettings *settings, Matrix *hand, int hidden, int wide, int detached, float phase, float strength);
}

inline void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

inline void Add(Vec3 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

inline void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

inline void Subtract(Vec3 *out, const Vec4 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

inline void Scale(Vec3 *out, float k, const Vec3 *in)
{
    out->x = k * in->x;
    out->y = k * in->y;
    out->z = k * in->z;
}

inline void AddScaled(Vec3 *out, const Vec3 *a, const Vec3 *b, float k)
{
    out->x = a->x + b->x * k;
    out->y = a->y + b->y * k;
    out->z = a->z + b->z * k;
}

inline float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

inline float Length(const Vec3 *v)
{
    return sqrtf(Dot(v, v));
}

inline void LookAlong(Basis *out, const Vec3 *forward, const Vec3 *guide)
{
    func_118060(&out->right, &out->up, forward, guide);
    Copy(&out->forward, forward);
}

inline void LookAlong(Basis *out, const Vec3 *forward, const Vec4 *guide, const Vec4 *alternate)
{
    func_117DC8(&out->right, &out->up, forward, guide, alternate);
    Copy(&out->forward, forward);
}

inline void Normalize(Vec3 *v)
{
    Scale(v, 1.0f / Length(v), v);
}

inline bool SetLength(Vec3 *out, const Vec3 *in, float length)
{
    float square = Dot(in, in);

    if (square < 2.3841858e-07f)
        return false;
    Scale(out, length / sqrtf(square), in);
    return true;
}

inline float DistanceSquared(const Vec4 *a, const Vec3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
}

inline void ClipToView(float *start, float *stop, const Vec3 *position, const Vec3 *direction, float length, float radius)
{
    func_10D930(start, stop, position, direction, D_001C9540[0], 5, length, radius);
}

inline float Fraction(float x)
{
    return x - floorf(x);
}

inline float HitPlane(const Vec3 *origin, const Vec3 *direction, const Plane *plane, float offset)
{
    float distance = plane->w - offset;
    float facing = -(direction->x * plane->x + direction->y * plane->y + direction->z * plane->z);
    float x = origin->x;
    float y = origin->y;
    float z = origin->z;
    float height;

    if (facing < 0.00048828125f)
        return -1.0e30f;
    height = x * plane->x + y * plane->y + z * plane->z;
    return (distance + height) / facing;
}

inline void Spring(float *value, float *speed)
{
    float next = (*speed + *value * (1.3333334f * STEP)) * 0.2635971f;
    float rest = *value * 0.2635971f;

    *value = next + rest;
    *speed = next - *value * (1.3333334f * STEP);
}

inline void DrawGlow(unsigned int texture, Glow *glow, GlowSettings *settings, const Vec3 *position, float size, int power)
{
    Quad *quads = func_0F88E8(1, 2);

    if (quads != 0) {
        RenderContext *context = func_08ECB0(D_001C2818, texture + 0x60000000 <= 0x1FFFFFFF);
        int count = func_0F8B00(quads, glow, settings, 2, size, 1.0f, 1.0f, position, power, context) - quads;

        if (count != 0)
            func_0F8980(count, texture);
    }
}

inline int GetPower(float length, float strength)
{
    if (length < 0.5f)
        return 0;
    return (int)(strength * 1000.0f);
}

inline float NearSize(float size, float square)
{
    float result = size;

    if (square < 6.25f)
        result = size * ((1.0f - sqrtf(square) * 0.4f) * 5.0f + 1.0f);
    return result;
}

inline void Emit(Emitter *emitter, Shape *shape, float *phase, float rate)
{
    float step;
    float start;
    float total;
    float count;

    if (rate != 0.0f)
        step = 1.0f / rate;
    else
        step = 0.0f;
    start = *phase;
    total = start + rate;
    count = floorf(total);
    if (count > 0.0f) {
        func_1732B0(emitter, shape, (int)count, (1.0f - start) * step, step);
        *phase = total - count;
    } else {
        *phase = total;
    }
}

void func_16B758(Gadget *gadget, Beam *beam, BeamSettings *settings, Matrix *hand, int hidden, int wide, int detached, float phase, float strength)
{
    Matrix *camera = func_0011C8();
    Basis basis;

    if (detached) {
        Vec3 guide;

        Add(&guide, &camera->right, &camera->up);
        Normalize(&guide);
        LookAlong(&basis, &beam->frame.forward, &guide);
    } else {
        LookAlong(&basis, &beam->frame.forward, &camera->forward, &camera->up);
    }
    Vec3 end;
    AddScaled(&end, &beam->muzzle, &beam->frame.forward, beam->length);
    if (phase > 0.0f) {
        float width = settings->width * phase;
        float start;
        float stop;

        beam->scroll_u = Fraction(beam->scroll_u + settings->speed_u);
        beam->scroll_v = Fraction(beam->scroll_v + settings->speed_v);
        ClipToView(&start, &stop, &beam->muzzle, &beam->frame.forward, beam->length, width);
        if (start < stop) {
            float half = (stop - start) * 0.5f;
            Vec3 center;

            AddScaled(&center, &beam->muzzle, &beam->frame.forward, start + half);
            func_16B508(D_00364F5C[detached], settings->layers, settings->layer_count, &basis, &center, width, half, beam->scroll_u * settings->repeat_u,
                        beam->scroll_v * settings->repeat_v);
        }
    }
    if (strength > 0.0f) {
        int power = GetPower(beam->length, strength);
        float size;
        float distance;

        Spring(&beam->pulse, &beam->pulse_speed);
        size = beam->pulse * strength + strength;
        func_0F7C60(&beam->end_glow, &settings->glow, 2);
        func_0F7C60(&beam->muzzle_glow, &settings->glow, 2);
        distance = HitPlane(&beam->muzzle, &beam->frame.forward, &D_001C9540[0]->planes[4], 0.2f);
        if (distance > 0.0f && distance < beam->length) {
            float near_size = size;
            float square;
            Vec3 hit;

            AddScaled(&hit, &beam->muzzle, &beam->frame.forward, distance);
            square = DistanceSquared(&func_0011C8()->position, &hit);
            near_size = NearSize(near_size, square);
            DrawGlow(settings->textures[0], &beam->end_glow, &settings->glow, &hit, near_size, power);
            func_168330(&beam->sound, 4, &hit, strength);
        } else {
            DrawGlow(settings->textures[0], &beam->end_glow, &settings->glow, &end, size, power);
            func_168330(&beam->sound, 4, &end, strength);
        }
        {
            float forward = strength * 0.15f;
            float muzzle_size = strength * 1.5f;
            float toward_camera = strength * 0.25f;
            Vec3 position;
            Vec3 offset;
            Vec3 toward;

            AddScaled(&position, &beam->muzzle, &beam->frame.forward, forward);
            Subtract(&offset, &camera->position, &position);
            if (SetLength(&toward, &offset, toward_camera)) {
                Vec3 glow;

                Add(&glow, &position, &toward);
                DrawGlow(settings->textures[detached], &beam->muzzle_glow, &settings->glow, &glow, muzzle_size, 0);
            }
        }
    } else {
        func_168330(&beam->sound, 4, &end, 0.0f);
    }
    beam->emitter.length = beam->length;
    if (beam->length > 0.0f)
        Emit(&beam->emitter, &D_001DB770, &beam->emit_phase, settings->emit_rate * (beam->emit_boost + 1.0f));
    beam->end = end;
}
