/* USA LEVEL_03.REL:0x0E8F98. Allocates and initializes a particle.
 * GNU EE divpad emits 564 of 568 bytes and first differs at +0x44.
 * Reopen with a prologue and call-scheduling explanation for the eight GPR and eight FPR inputs.
 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Particle Particle;

typedef struct {
    Vec3 velocity;
    float direction_x;
    float direction_z;
    float zero;
    float age_step;
    float parameter_40;
    float parameter_44;
    float parameter_48;
    float parameter_4C;
    float parameter_50;
    unsigned int color_54;
    unsigned int color_58;
    float parameter_5C;
    float parameter_60;
} ParticleMotion;

struct Particle {
    void (*update)(Particle *);
    char unknown_04[4];
    unsigned int color;
    Vec3 position;
    float angle_parameter;
    float angle_sine;
    float angle_cosine;
    ParticleMotion motion;
};

typedef struct {
    unsigned short id;
    unsigned short unknown;
} ParticleType;

extern ParticleType D_002B2C40[];
extern Particle *func_0935B8(int kind, int mode, unsigned short type, int flags, int option);
extern void func_0E91D0(Particle *particle);
extern int rand(void);
extern float cosf(float value);
extern float sqrtf(float value);

void func_0E8F98(int kind, const Vec3 *position, const Vec3 *velocity,
                 const Vec3 *direction, unsigned int color,
                 unsigned int final_color, int type, int mode,
                 float parameter_40, float parameter_44, float angle_parameter,
                 float parameter_50, float duration, float parameter_48,
                 float parameter_5C, float parameter_60)
{
    Particle *particle = func_0935B8(kind, mode, D_002B2C40[type].id, 0, 0);

    if (particle != 0) {
        float angle;
        float cosine;
        float sine;
        float age_step;
        ParticleMotion *motion;

        particle->color = color;
        particle->angle_parameter = angle_parameter;
        particle->update = func_0E91D0;
        motion = &particle->motion;
        angle = (float)rand() * 4.656612873077393e-10f * 6.283185482025146f
                - 3.141592741012573f;
        cosine = cosf(angle);
        sine = sqrtf(1.0f - cosine * cosine);
        if (angle < 0.0f) {
            sine = -sine;
        }
        particle->angle_sine = sine;
        particle->angle_cosine = cosine;
        age_step = 0.033333335f / duration;

        particle->position.x = position->x;
        particle->position.y = position->y;
        particle->position.z = position->z;
        motion->velocity.x = velocity->x;
        motion->velocity.y = velocity->y;
        motion->velocity.z = velocity->z;
        motion->direction_x = direction->x;
        motion->direction_z = direction->z;
        motion->parameter_60 = parameter_60;
        motion->zero = 0.0f;
        motion->age_step = age_step;
        motion->parameter_40 = parameter_40;
        motion->parameter_44 = parameter_44;
        motion->parameter_48 = parameter_48;
        motion->parameter_4C = angle_parameter;
        motion->parameter_50 = parameter_50;
        motion->color_54 = color;
        motion->color_58 = final_color;
        motion->parameter_5C = parameter_5C;
    }
}
