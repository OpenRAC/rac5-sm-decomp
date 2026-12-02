/*
 * Updates linked particle batches with 80-byte records and reprocesses swapped-in records.
 *
 * The pinned route emits 588 of 604 bytes.
 * Linked comparisons differ by 151 words starting at +0x0.
 *
 * Recover the loop-carried velocity subobject address and compare its use on
 * both paths through removal.
 */

typedef struct {
    float x, y, z;
} Vector;

typedef struct {
    Vector position;
    Vector velocity;
    float angle;
    float gravity;
    float life;
    unsigned char reserved24[8];
    float rotation_x;
    float rotation_y;
    float rotation_cos;
    float rotation_sin;
    float angle_step;
    unsigned char reserved40[4];
    float drag;
    float delay;
    unsigned char reserved4c[4];
} Particle;

typedef struct ParticleBatch {
    struct ParticleBatch *previous;
    struct ParticleBatch *next;
    Particle *particles;
    unsigned short first;
    unsigned short count;
} ParticleBatch;

void func_108F58(ParticleBatch *head)
{
    ParticleBatch *batch;

    for (batch = head->next; batch != head; batch = batch->next) {
        Particle *first = batch->particles + batch->first;
        Particle *end = first + batch->count;
        Particle *particle = first;

        do {
            if (particle->delay != 0.0f) {
                particle->delay -= 1.0f;
                if (!(particle->delay <= 0.0f)) {
                    ++particle;
                    continue;
                }
                particle->delay = 0.0f;
            }

            particle->life -= 1.0f;
            if (particle->life <= 0.0f) {
                if (particle == first) {
                    ++first;
                    ++particle;
                } else {
                    --end;
                    *particle = *end;
                }
            } else {
                float x, y, rx, ry;

                particle->velocity.y -= particle->gravity;
                particle->position.x += particle->velocity.x;
                particle->position.y += particle->velocity.y;
                particle->position.z += particle->velocity.z;

                particle->velocity.x *= particle->drag;
                if (particle->velocity.y > 0.0f)
                    particle->velocity.y *= particle->drag;
                particle->velocity.z *= particle->drag;

                x = particle->rotation_x;
                y = particle->rotation_y;
                rx = particle->rotation_sin * x - particle->rotation_cos * y;
                ry = particle->rotation_sin * y + particle->rotation_cos * x;
                particle->rotation_y = ry;
                particle->angle += particle->angle_step;
                particle->rotation_x = rx;
                ++particle;
            }
        } while (particle != end);

        batch->count = end - first;
        batch->first = first - batch->particles;
    }
}
