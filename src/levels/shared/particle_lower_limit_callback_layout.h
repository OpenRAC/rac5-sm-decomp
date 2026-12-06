struct RequestVector {
    float x, y, z;
};
struct ParticleRange;

typedef struct {
    float acceleration;
    float speed;
    float floor;
    struct RequestVector direction;
    const struct ParticleRange *range;
} Motion;

typedef struct {
    char pad00[0xC];
    struct RequestVector position;
    char pad18[0xC];
    Motion motion;
} Particle;

struct ActiveParticle { void *record; };
extern struct ActiveParticle D_001F6398;
extern void func_0E7690(const struct RequestVector *position,
                        const struct RequestVector *direction,
                        const struct ParticleRange *range);
extern void func_097840(void *element);
