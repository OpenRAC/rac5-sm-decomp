/* RAC5 role
 * Symbol: func_0F3CC8
 * Name: EmitDebrisParticles
 * Kind: descriptive
 * Subsystem: Effects / Particles
 * Confidence: high
 * Behavior: Emits a number of particles from one point. Each particle gets a
 *   direction with a random height and a random angle, turned by the matrix of
 *   the emitter, a random distance from the point, a random speed plus the
 *   velocity of the emitter, a random size, life and color between two limits,
 *   and one of eight orientations of a random frame of its texture. The floor
 *   height and three more values of the type go unchanged into the particle.
 * Evidence: func_08CFE0 is PAR_Emit__FPiii and hands out records of 60
 *   bytes. The constants 16807, 127773 and 2836 are those of the random step
 *   in the other emitters. The texture size is divided by the column and row
 *   counts of the type. LEVEL_01_165320.c calls this function three times with
 *   its own height as the floor value. The names of the three unchanged values
 *   are not certain.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x0F3CC8; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x0F3CC8 */
typedef struct {
    union {
        struct {
            float x, y, z;
        };
        float v[3];
    };
} Vec3;

typedef struct {
    float m[3][4];
} Matrix;

typedef struct {
    float radius;
    float size_min;
    float size_max;
    float speed_min;
    float speed_max;
    float gravity;
    unsigned int life_min;
    unsigned int life_max;
    float bounce;
    float friction;
    unsigned int color_min;
    unsigned int color_max;
    unsigned short columns;
    unsigned short rows;
} ParticleType;

typedef struct {
    Vec3 position;
    Vec3 velocity;
    const Matrix *matrix;
    float height_min;
    float height_max;
    float floor;
    const ParticleType *type;
} Emitter;

typedef struct {
    Vec3 position;
    Vec3 velocity;
    unsigned int color;
    float size;
    float floor;
    float gravity;
    float bounce;
    float friction;
    unsigned int first_corner;
    unsigned int last_corner;
    unsigned short orientation;
    unsigned short life;
} Particle;

extern "C" {
extern int rand(void);
extern float cosf(float x);
extern float fabsf(float x);
extern float sqrtf(float x);
extern Particle *func_08CFE0(int *granted, int stream, int count);
extern int func_08D230(int stream);
extern unsigned int func_09AA30(int texture);
extern void func_1169F0(Vec3 *out, const Matrix *matrix, const Vec3 *in);
extern unsigned int func_1BE6B8(float value);
void func_0F3CC8(int stream, const Emitter *emitter, int count, float age, float interval);
}

static inline float NextRandom(float seed)
{
    float quotient = (float)(int)(seed * 7.826379260222893e-06f);

    return fabsf((seed - quotient * 127773.0f) * 16807.0f - quotient * 2836.0f);
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float SineFromCosine(float angle, float cosine)
{
    float sine = Sqrt(1.0f - cosine * cosine);

    if (angle < 0.0f)
        sine = -sine;
    return sine;
}

static inline void Set(Vec3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static inline void AddTo(Vec3 *out, const Vec3 *v)
{
    out->x += v->x;
    out->y += v->y;
    out->z += v->z;
}

void func_0F3CC8(int stream, const Emitter *emitter, int count, float age, float interval)
{
    float speed_min = emitter->type->speed_min;
    float speed_scale = (emitter->type->speed_max - speed_min) * 4.656612873077393e-10f;
    float size_min = emitter->type->size_min;
    float size_scale = (emitter->type->size_max - size_min) * 4.656612873077393e-10f;
    float radius_scale = emitter->type->radius * 4.656612873077393e-10f;
    float life_min = (float)emitter->type->life_min;
    float life_scale = ((float)emitter->type->life_max - life_min) * 4.656612873077393e-10f;
    const Vec3 *velocity = &emitter->velocity;
    float floor = emitter->floor;
    float height_min = emitter->height_min;
    float height_scale = (emitter->height_max - height_min) * 4.656612873077393e-10f;
    unsigned int columns = emitter->type->columns;
    unsigned int rows = emitter->type->rows;
    unsigned int frames = columns * rows;
    unsigned int texture = ((unsigned int)func_08D230(stream) >> 16) & 0x7FF;
    unsigned int texture_height = func_09AA30(texture);
    unsigned int texture_width = func_09AA30(texture);
    unsigned int height = texture_height / rows;
    unsigned int width = texture_width / columns;
    float bounce = emitter->type->bounce;
    float friction = emitter->type->friction;
    float gravity = emitter->type->gravity;
    const Matrix *matrix = emitter->matrix;
    unsigned int color_min = emitter->type->color_min;
    unsigned int color_max = emitter->type->color_max;
    float alpha = (float)((color_min >> 24) & 0xFF);
    float red = (float)(color_min & 0xFF);
    float green = (float)((color_min >> 8) & 0xFF);
    float blue = (float)((color_min >> 16) & 0xFF);
    float alpha_scale = ((float)((color_max >> 24) & 0xFF) - alpha) * 4.656612873077393e-10f;
    float red_scale = ((float)(color_max & 0xFF) - red) * 4.656612873077393e-10f;
    float green_scale = ((float)((color_max >> 8) & 0xFF) - green) * 4.656612873077393e-10f;
    float blue_scale = ((float)((color_max >> 16) & 0xFF) - blue) * 4.656612873077393e-10f;
    float x = emitter->position.x;
    float y = emitter->position.y;
    float z = emitter->position.z;
    float seed = (float)rand();
    int granted;

    while (count > 0) {
        Particle *list = func_08CFE0(&granted, stream, count);
        Particle *particle;
        Particle *end;

        if (granted == 0)
            break;
        end = list + granted;
        for (particle = list; particle != end; particle++) {
            float r1 = NextRandom(seed);
            float r2 = NextRandom(r1);
            float r3 = NextRandom(r2);
            float r4 = NextRandom(r3);
            float r5 = NextRandom(r4);
            float r6 = NextRandom(r5);
            float r7 = NextRandom(r6);
            float r8 = NextRandom(r7);
            float r9 = NextRandom(r8);
            float radius, size, speed, up, angle;
            unsigned int life, orientation, frame, top, left, bottom, right;
            unsigned int a, r, g, b;

            radius = radius_scale * r1 + 0.0f;
            size = size_min + size_scale * r2;
            life = func_1BE6B8(life_min + life_scale * r3);
            speed = speed_min + speed_scale * r4;
            up = height_min + height_scale * r5;
            angle = r6 * 2.925836239953128e-09f + -3.1415927410125732f;
            orientation = func_1BE6B8(r7) >> 28;
            frame = (func_1BE6B8(r8) >> 15) % frames;
            seed = r9;
            top = frame / columns * height;
            left = frame % columns * width;
            bottom = top + height;
            right = left + width;
            if (orientation >= 4) {
                particle->orientation = orientation - 4;
                particle->first_corner = top | (right << 16);
                particle->last_corner = bottom | (left << 16);
            } else {
                particle->orientation = orientation;
                particle->first_corner = top | (left << 16);
                particle->last_corner = bottom | (right << 16);
            }
            float cosine = cosf(angle);
            float sine = SineFromCosine(angle, cosine);
            float flat = Sqrt(1.0f - up * up);
            Vec3 local;
            Vec3 unit;
            Vec3 direction = { { { cosine * flat, sine * flat, up } } };

            unit = direction;
            local = unit;
            func_1169F0(&direction, matrix, &local);
            a = func_1BE6B8(alpha + alpha_scale * r9);
            r = func_1BE6B8(red + red_scale * r9);
            g = func_1BE6B8(green + green_scale * r9);
            b = func_1BE6B8(blue + blue_scale * r9);
            particle->gravity = gravity;
            Set(&particle->position, x + direction.x * radius, y + direction.y * radius, z + direction.z * radius);
            Set(&particle->velocity, direction.x * speed, direction.y * speed, direction.z * speed);
            AddTo(&particle->velocity, velocity);
            particle->color = (a << 24) | (b << 16) | (g << 8) | r;
            particle->size = size;
            particle->life = life;
            particle->floor = floor;
            particle->friction = friction;
            particle->bounce = bounce;
        }
        count -= granted;
    }
}
