/* RAC5 role
 * Symbol: func_19A7E0
 * Name: UpdateGuardBeam
 * Kind: descriptive
 * Subsystem: Enemies / Guard beam
 * Confidence: medium
 * Behavior: On its first run it places four points along two axes of the
 *   object, creates one beam segment for each with a width that grows from the
 *   first to the last, and hides them. Every frame it compares the squared
 *   distance between the listener and the object with the square of the
 *   object's radius byte, shows or hides the four segments when that result
 *   changes, starts the beam sound when the listener is within 8 units and no
 *   sound plays, and stops the sound outside the radius.
 * Evidence: The body is Lvl07GuardBeam::update in the class table.
 *   func_1EF048 creates a segment, func_01A9F0 returns the point that
 *   distances are measured from, func_082B38 starts a sound with the values of
 *   a tone record and func_082CA0 stops one. The roles of the values at 0, 4
 *   and 8 of the configuration follow from their use as length and widths.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x19A7E0; one complete USA placement
 */

/* LEVEL_07.REL:0x19A7E0 */
struct Vec3 {
    float x;
    float y;
    float z;
};

struct Vec4 {
    float x;
    float y;
    float z;
    float w;
};

struct Config {
    float length;
    float start_width;
    float end_width;
};

struct Segment {
    char pad00[0x3C];
    unsigned char hidden;
    char pad3D[3];
};

struct State {
    char pad00[8];
    Vec3 points[4];
    Segment segments[4];
    char *sound;
    unsigned char on;
};

struct Tone {
    char pad00[0x14];
    float volume;
    float pitch;
    float attenuation;
    float range;
};

struct Object {
    Vec3 right;
    char pad0C[4];
    Vec3 up;
    char pad1C[0x14];
    Vec3 pos;
    char pad3C[0xA];
    unsigned char ready;
    char pad47[0xD];
    Config *config;
    State *state;
    char pad5C[0x1B];
    unsigned char radius;
};

struct BeamResources {
    int count;
    Tone *tone;
};

extern char D_0021D000[];
extern BeamResources D_0021D050;

extern "C" int func_1EF048(float width, Segment *segment, void *texture, int count, int point, float *axis, int up);
extern "C" void func_01A9F0(Vec4 *out);
extern "C" unsigned int func_1FF5F0(float value);
extern "C" void func_082CA0(char *record);
extern "C" void func_082B38(void *object, Tone *sound, char **voice, int loop, int a4, int a5, int priority, int a7, float volume, float pitch, float attenuation, float range);

inline void AddScaled(Vec3 *out, const Vec3 *a, const Vec3 *b, float k)
{
    out->x = a->x + b->x * k;
    out->y = a->y + b->y * k;
    out->z = a->z + b->z * k;
}

inline void Sub(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

inline float LengthSquared(const Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

inline unsigned int Square(const unsigned int &v)
{
    return v * v;
}

inline bool IsWithin(float distance_squared, unsigned char radius)
{
    return Square(radius) > func_1FF5F0(distance_squared);
}

inline void SetHidden(Segment *segment, int hidden)
{
    segment->hidden = hidden;
}

inline void PlayTone(Object *object, Tone *tone, char **handle)
{
    if (tone)
        func_082B38(object, tone, handle, 0, 0, 0, 0, 1, tone->volume, tone->pitch, tone->attenuation, tone->range);
}

extern "C" void func_19A7E0(Object *object)
{
    Config *config = object->config;
    State *state = object->state;
    Vec4 listener;
    Vec3 offset;
    float distance_squared;
    bool near;

    if (!object->ready) {
        unsigned int i;

        for (i = 0; i < 4; i++) {
            float t = (float)i * 0.25f;
            float width = (config->end_width - config->start_width) * t + config->start_width;

            AddScaled(&state->points[i], &object->pos, &object->right, -width);
            AddScaled(&state->points[i], &state->points[i], &object->up, t * config->length);
            func_1EF048(width + width, &state->segments[i], D_0021D000, D_0021D050.count, (int)&state->points[i], &object->right.x, (int)&object->up);
            SetHidden(&state->segments[i], 1);
        }
        object->ready = 1;
    }
    func_01A9F0(&listener);
    Sub(&offset, (Vec3 *)&listener, &object->pos);
    distance_squared = LengthSquared(&offset);
    near = IsWithin(distance_squared, object->radius);
    if (!state->on) {
        if (near) {
            unsigned int i;

            for (i = 0; i < 4; i++)
                SetHidden(&state->segments[i], 0);
            state->on = 1;
        }
    } else if (!near) {
        unsigned int i;

        for (i = 0; i < 4; i++)
            SetHidden(&state->segments[i], 1);
        state->on = 0;
    }
    if (near) {
        if (!state->sound && distance_squared <= 64.0f)
            PlayTone(object, D_0021D050.tone, &state->sound);
    } else {
        if (state->sound)
            func_082CA0(state->sound);
    }
}
