/*
 * GNU EE divpad trial: 1332/1376 bytes at both placements, 331 differing words,
 * first difference at +0x00. Import placement and alternate bindings remain open.
 * Confirm the particle allocation call contract and the alternate level bindings.
 */
/* Emits the transition marker and up to three particles around the anchor. */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct Particle Particle;

struct Particle {
    void (*update)(Particle *);
    unsigned int field04;
    unsigned int flags;
    Vec4 origin;
    unsigned int color;
    Vec4 destination;
    int lifetime;
    Vec3 displacement;
    const Vec3 *anchor;
    Vec3 drift;
    void *owner;
    unsigned char sprite;
};

extern unsigned int D_002AD6C0[];
extern unsigned int D_0020A774;
extern int func_09B308(int, int);
extern void func_09C7A0(int context, float *position, int tag,
                       float width, float height, unsigned int color, int mode);
extern void *func_095938(int layer, int blend, unsigned int texture, int kind);
extern void func_1DC7B8(Particle *);
extern void *memset(void *, int, unsigned int);
extern int rand(void);
extern float cosf(float);
extern float sqrtf(float);

static __inline__ float RandomSigned(void)
{
    return (float)rand() * 9.313225746154785e-10f - 1.0f;
}

static __inline__ float RandomAngle(void)
{
    return (float)rand() * 2.925836239953128e-9f - 3.1415927410125732f;
}

static __inline__ float SignedSine(float angle, float cosine)
{
    float sine = sqrtf(1.0f - cosine * cosine);

    if (angle < 0.0f)
        sine = -sine;
    return sine;
}

void func_1DC258(void *owner, const Vec3 *anchor)
{
    Vec4 origin, destination;
    unsigned int tag;
    int i;

    memset(&origin, 0, sizeof(origin));
    origin.w = 1.0f;
    memset(&destination, 0, sizeof(destination));
    destination.w = 1.0f;
    origin.x = anchor->x;
    origin.y = anchor->y;
    origin.z = anchor->z;
    tag = (D_002AD6C0[0x90 / 4] << 16) | 0x580074C4u;
    D_0020A774 = ~0u;
    for (i = 0; i < 1; ++i) {
        if (D_0020A774 & (1u << i)) {
            func_09C7A0(func_09B308(i, 0), &origin.x,
                       tag, 1.0f, 1.0f, 0xFFFF5500u, 0);
        }
    }

    for (i = 0; i < 3; ++i) {
        float angle, cosine, sine, radial, scale;
        unsigned int shade;
        Particle *particle;

        destination.z = RandomSigned();
        angle = RandomAngle();
        cosine = cosf(angle);
        sine = SignedSine(angle, cosine);
        radial = sqrtf(1.0f - destination.z * destination.z);
        destination.y = sine * radial;
        destination.x = cosine * radial;
        scale = (float)rand() * 4.656612873077393e-10f * 1.3f + 0.7f;
        destination.z = origin.z + destination.z * scale;
        destination.x = origin.x + destination.x * scale;
        destination.y = origin.y + destination.y * scale;
        particle = func_095938(0, 1, (unsigned short)D_002AD6C0[0xC4 / 4], 0);
        if (particle == 0)
            break;

        particle->flags = 0xFF000000u;
        shade = (unsigned char)(rand() % 255);
        particle->destination.w = 0.1f;
        particle->update = func_1DC7B8;
        particle->origin.w = 0.1f;
        particle->color = shade + (shade << 8) + (shade << 16);
        particle->origin.x = origin.x;
        particle->origin.y = origin.y;
        particle->origin.z = origin.z;
        particle->destination.x = destination.x;
        particle->destination.y = destination.y;
        particle->destination.z = destination.z;
        particle->lifetime = 10;
        particle->owner = owner;
        particle->anchor = anchor;

        particle->drift.z = RandomSigned();
        angle = RandomAngle();
        cosine = cosf(angle);
        sine = SignedSine(angle, cosine);
        radial = sqrtf(1.0f - particle->drift.z * particle->drift.z);
        particle->drift.x = cosine * radial;
        particle->drift.y = sine * radial;
        scale = (float)rand() * 4.656612873077393e-10f * 0.4f + 0.0f;
        particle->drift.x *= scale;
        particle->drift.y *= scale;
        particle->drift.z *= scale;
        particle->origin.x += particle->drift.x;
        particle->origin.y += particle->drift.y;
        particle->origin.z += particle->drift.z;
        particle->displacement.x = destination.x - origin.x;
        particle->displacement.y = destination.y - origin.y;
        particle->displacement.z = destination.z - origin.z;
        particle->sprite = 0xEA + rand() % 14;
    }
}
