/* RAC5 role
 * Symbol: func_071858
 * Name: SpawnExplosionParticles
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Starts the particles of an explosion at the place of a matrix.
 *   For each of the passes named in the settings it picks a random point near
 *   the place and a random direction to its front, side and top, and emits
 *   smoke, a second larger smoke layer, a flash, a trail and rising dust, each
 *   only when switched on and only at its own interval of passes. Only one
 *   pass is made when the place is outside the view of the camera. A complete
 *   run also adds one large glare a quarter of the way from the place to the
 *   camera.
 * Evidence: The body fills records of 0x50 bytes that func_097AF0 grants for
 *   the emitters D_001FF07C, D_001FF080, D_001FF084 and D_001FF088, with
 *   position, velocity, size, drag, life, fade rate, growth, color, and two
 *   angles kept as cosine and sine, as the burst emitter of LEVEL_01 at
 *   0x109E18 does. The function at 0x078F08 creates these four emitters.
 *   func_0DD680 receives the position and the unit direction of the trail. The
 *   angle between the forward row of the matrix from func_000F68 and the
 *   direction to the place is compared with 0.82. The accepted caller at
 *   0x1842D0 finishes an effect, shakes the camera and calls this function
 *   with the place of its object. The names of the layers are inferred from
 *   their use.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x071858; 7 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x071858 */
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

typedef struct Matrix {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct Config {
    float speed_min_00;
    float speed_max_04;
    float smoke_size_min_08;
    float smoke_size_max_0C;
    float smoke_drag_10;
    float smoke_gravity_14;
    float smoke_life_min_18;
    float smoke_life_max_1C;
    float smoke_fade_20;
    unsigned int smoke_interval_24;
    unsigned char smoke_on_28;
    char pad_29[3];
    float flash_size_min_2C;
    float flash_size_max_30;
    float flash_life_34;
    float flash_fade_38;
    float flash_radius_3C;
    float flash_drag_40;
    unsigned int flash_interval_44;
    unsigned char flash_on_48;
    unsigned char flash_delay_49;
    char pad_4A[2];
    float trail_speed_4C;
    float trail_distance_50;
    float trail_width_54;
    float trail_lifetime_58;
    unsigned int trail_interval_5C;
    unsigned char trail_on_60;
    char pad_61[3];
    float dust_rise_min_64;
    float dust_rise_max_68;
    float dust_size_6C;
    float dust_life_70;
    float dust_fade_74;
    unsigned int dust_color_78;
    unsigned int dust_interval_7C;
    unsigned char dust_on_80;
    char pad_81[3];
    float glare_size_84;
    float glare_growth_88;
    float glare_life_8C;
    float glare_fade_90;
    unsigned char glare_on_94;
    char pad_95[3];
    unsigned int count_98;
    unsigned char trail_flag_9C;
} Config;

typedef struct Particle {
    Vec3 position_00;
    Vec3 velocity_0C;
    float size_18;
    float drag_1C;
    float life_20;
    float fade_time_24;
    float fade_rate_28;
    float turn_cosine_2C;
    float turn_sine_30;
    float spin_sine_34;
    float spin_cosine_38;
    float growth_3C;
    unsigned int color_40;
    float gravity_44;
    float wobble_48;
    int field_4C;
} Particle;

extern int D_001FF07C;
extern int D_001FF080;
extern int D_001FF084;
extern int D_001FF088;
extern const Matrix D_00220D40;
extern const Vec3 D_00220DF8;

extern int rand(void);
extern float acosf(float x);
extern float cosf(float x);
extern float sqrtf(float x);
extern Matrix *func_000F68(void);
extern Particle *func_097AF0(int *granted, int emitter, int wanted);
extern void func_0DD680(int group, const Vec4 *origin, const Vec4 *direction, float speed, float distance, float width, unsigned int color,
                        unsigned int end_color, float shrink, float lifetime, int mode, float scale, int style, int flag);

static __inline__ float Random(void)
{
    return rand() * 4.656612873077393e-10f;
}

static __inline__ float RandomBelow(float limit)
{
    return limit * Random();
}

static __inline__ float RandomRange(float low, float high)
{
    return low + RandomBelow(high - low);
}

static __inline__ float RandomOffset(float width)
{
    return width * Random() - width * 0.5f;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ const float *ClampRef(const float *value, const float *low, const float *high)
{
    if (*value < *low) {
        return low;
    }
    if (*high < *value) {
        return high;
    }
    return value;
}

static __inline__ float Clamp(float value, float low, float high)
{
    return *ClampRef(&value, &low, &high);
}

static __inline__ void Copy(Vec3 *out, const Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Copy4(Vec4 *out, const Vec4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
    out->w = v->w;
}

static __inline__ void Sub(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(Vec4 *out, float k, const Vec4 *v)
{
    out->x = k * v->x;
    out->y = k * v->y;
    out->z = k * v->z;
}

static __inline__ void Add(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ float Dot(const Vec4 *a, const Vec4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float Length(const Vec4 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void SetLength(Vec4 *v, float length)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float k;

    if (!(square < 2.3841858e-7f)) {
        k = length / Sqrt(square);
        v->x *= k;
        v->y *= k;
        v->z *= k;
    }
}

static __inline__ int RandomIndex(int count)
{
    if (count != 0) {
        return rand() % count;
    }
    return 0;
}

static __inline__ float SineFromCosine(float angle, float cosine)
{
    float sine = Sqrt(1.0f - cosine * cosine);

    if (angle < 0.0f) {
        sine = -sine;
    }
    return sine;
}

/* Half a turn rate in units of a frame. */
#define SPIN_STEP(spin) ((spin) * 0.5f * 0.033333335f * 60.0f)

static __inline__ void InitParticle(Particle *p, const Vec3 *position, const Vec3 *velocity, float size, float drag, float growth, float life, float fade,
                                    float gravity, float wobble, float spin, unsigned int color)
{
    float turn;
    float cosine;
    float sine;

    Copy(&p->position_00, position);
    Copy(&p->velocity_0C, velocity);
    p->size_18 = size;
    p->drag_1C = drag;
    p->life_20 = life;
    p->fade_time_24 = fade;
    p->growth_3C = growth;
    p->color_40 = color;
    p->gravity_44 = gravity;
    p->wobble_48 = wobble;
    p->field_4C = 0;
    p->fade_rate_28 = (float)(color >> 24) / p->fade_time_24;
    turn = RandomRange(-3.1415927f, 3.1415927f);
    cosine = cosf(turn);
    sine = SineFromCosine(turn, cosine);
    p->turn_cosine_2C = cosine;
    p->turn_sine_30 = sine;
    cosine = cosf(spin);
    sine = SineFromCosine(spin, cosine);
    p->spin_sine_34 = sine;
    p->spin_cosine_38 = cosine;
}

void func_071858(const Matrix *place, const Config *config, const unsigned int *colors)
{
    const Matrix *camera = func_000F68() ? func_000F68() : &D_00220D40;
    unsigned int count = config->count_98;
    Vec4 delta;
    Vec4 position;
    Vec4 direction;
    Vec4 side;
    Vec4 up;
    Vec4 point;
    float distance;
    int wanted;
    int smoke_count;
    int cloud_count;
    int dust_count;
    int glare_count;
    Particle *smoke;
    Particle *smoke_end;
    Particle *cloud;
    Particle *cloud_end;
    Particle *dust;
    Particle *dust_end;
    unsigned int i;

    Sub(&delta, &place->position, &camera->position);
    distance = Length(&delta);
    /* Outside the view of the camera one pass is enough. */
    if (distance > 0.001f) {
        if (acosf(Clamp(Dot(&camera->forward, &delta) / distance, -1.0f, 1.0f)) > 0.8203048f) {
            count = 1;
        }
    }
    wanted = 0;
    if (config->smoke_on_28) {
        wanted = (count - 1) / config->smoke_interval_24 + 1;
    }
    if (config->flash_on_48) {
        wanted += (count - 1) / config->flash_interval_44 + 1;
    }
    smoke_count = 0;
    smoke = wanted > 0 ? func_097AF0(&smoke_count, D_001FF07C, wanted) : 0;
    smoke_end = smoke + smoke_count;
    cloud_count = 0;
    wanted = config->smoke_on_28 ? (count - 1) / config->smoke_interval_24 + 1 : 0;
    cloud = wanted > 0 ? func_097AF0(&cloud_count, D_001FF080, wanted) : 0;
    cloud_end = cloud + cloud_count;
    dust_count = 0;
    wanted = config->dust_on_80 ? (count - 1) / config->dust_interval_7C + 1 : 0;
    dust = wanted > 0 ? func_097AF0(&dust_count, D_001FF084, wanted) : 0;
    dust_end = dust + dust_count;
    for (i = 0; i < count; i++) {
        float ahead;
        float across;
        float above;
        float speed;

        Copy4(&position, &place->position);
        position.x += RandomOffset(0.7f);
        position.y += RandomOffset(0.7f);
        position.z += RandomOffset(0.7f);
        ahead = RandomRange(0.01f, 1.0f);
        across = RandomRange(0.01f, 2.0f) - 1.0f;
        above = RandomRange(0.01f, 1.0f);
        Scale(&direction, ahead, &place->forward);
        Scale(&side, across, &place->right);
        Scale(&up, above, &place->up);
        direction.x += side.x + up.x;
        direction.y += side.y + up.y;
        direction.z += side.z + up.z;
        speed = RandomRange(config->speed_min_00, config->speed_max_04);
        SetLength(&direction, speed);
        if (config->smoke_on_28 && i % config->smoke_interval_24 == 0) {
            float life = RandomRange(config->smoke_life_min_18, config->smoke_life_max_1C);
            float size = RandomRange(config->smoke_size_min_08, config->smoke_size_max_0C);
            float growth = -(size - RandomRange(0.025f, 0.075f)) / life;
            float spin = SPIN_STEP(RandomRange(0.0f, 0.2f));

            if (RandomIndex(2) == 0) {
                spin = -spin;
            }
            if (smoke != smoke_end) {
                InitParticle(smoke, (Vec3 *)&position, (Vec3 *)&direction, size, config->smoke_drag_10, growth, life, config->smoke_fade_20, config->smoke_gravity_14, 0.0f, spin, colors[0]);
                smoke++;
            }
            if (cloud != cloud_end) {
                InitParticle(cloud, (Vec3 *)&position, (Vec3 *)&direction, size * 1.3f, config->smoke_drag_10, growth, life, config->smoke_fade_20, config->smoke_gravity_14, 0.0f, spin, colors[1]);
                cloud++;
            }
        }
        if (config->flash_on_48 && i % config->flash_interval_44 == 0 && smoke != smoke_end) {
            float size;
            float growth;
            float spin;
            float delay;
            float radius = config->flash_radius_3C;

            Copy4(&point, &place->position);
            point.x += RandomBelow(radius) - config->flash_radius_3C;
            point.y += RandomBelow(radius) - config->flash_radius_3C;
            point.z += RandomBelow(radius) - config->flash_radius_3C;
            size = RandomRange(config->flash_size_min_2C, config->flash_size_max_30);
            growth = -((size - 0.05f) / 30.000597f);
            spin = SPIN_STEP(RandomRange(0.03f, 0.2f));
            delay = config->flash_delay_49 ? (i + 1) * 0.016667f * 30.0f : 0.0f;
            InitParticle(smoke, (Vec3 *)&point, &D_00220DF8, size, config->flash_drag_40, growth, config->flash_life_34, config->flash_fade_38, 1.0f, delay, spin, colors[0]);
            smoke++;
        }
        if (config->trail_on_60 && i % config->trail_interval_5C == 0) {
            Scale(&point, 1.0f / speed, &direction);
            func_0DD680(0, &position, &point, config->trail_speed_4C, config->trail_distance_50, config->trail_width_54, colors[2], 0, 0.0f, config->trail_lifetime_58, 0, 1.0f, 3, config->trail_flag_9C);
        }
        if (config->dust_on_80 && i % config->dust_interval_7C == 0 && dust != dust_end) {
            direction.x = direction.z = 0.0f;
            direction.y = RandomRange(config->dust_rise_min_64, config->dust_rise_max_68);
            position.x += RandomOffset(1.5f);
            position.y += RandomOffset(1.5f);
            position.z += RandomOffset(1.5f);
            InitParticle(dust, (Vec3 *)&position, (Vec3 *)&direction, config->dust_size_6C, 0.0f, config->dust_size_6C * 0.2f, config->dust_life_70, config->dust_fade_74, 1.0f, 0.0f, SPIN_STEP(0.02f), config->dust_color_78);
            dust++;
        }
    }
    if (count >= config->count_98 && config->glare_on_94) {
        Particle *glare = func_097AF0(&glare_count, D_001FF088, 1);

        if (glare != 0) {
            Sub(&position, &camera->position, &place->position);
            Scale(&position, 0.25f, &position);
            Add(&direction, &place->position, &position);
            InitParticle(glare, (Vec3 *)&direction, &D_00220DF8, config->glare_size_84, 0.0f, config->glare_growth_88, config->glare_life_8C, config->glare_fade_90, 0.0f, 0.0f, SPIN_STEP(0.1f), colors[3]);
        }
    }
}
