/*
 * Updates linked particle batches with 76-byte records and reprocesses swapped-in records.
 *
 * The pinned route emits 508 of 532 bytes.
 * Linked comparisons differ by 133 words starting at +0x0.
 *
 * Recover the position subobject address and trace its live range on the
 * active and removal paths.
 */

typedef struct {
    float x, y, z;
} Vector;

typedef struct {
    float time;
    float time_step;
    Vector position;
    Vector velocity;
    unsigned char reserved20[4];
    float gravity;
    unsigned char reserved28[8];
    float rotation_x;
    float rotation_y;
    float rotation_cos;
    float rotation_sin;
    unsigned char reserved40[4];
    float horizontal_drag;
    float vertical_drag;
} Particle;

typedef struct ParticleBatch {
    struct ParticleBatch *previous;
    struct ParticleBatch *next;
    Particle *particles;
    unsigned short first;
    unsigned short count;
} ParticleBatch;

void func_101890(ParticleBatch *head)
{
    ParticleBatch *batch;

    for (batch = head->next; batch != head; batch = batch->next) {
        Particle *first = batch->particles + batch->first;
        Particle *end = first + batch->count;
        Particle *particle = first;

        do {
            float time = particle->time;

            if (time < 0.0f) {
                float vx = particle->velocity.x * particle->horizontal_drag;
                float vy = particle->velocity.y * particle->vertical_drag - particle->gravity;
                float vz = particle->velocity.z * particle->horizontal_drag;
                float x = particle->rotation_x;
                float y = particle->rotation_y;
                float rx = particle->rotation_cos * x - particle->rotation_sin * y;
                float ry = particle->rotation_cos * y + particle->rotation_sin * x;

                particle->velocity.x = vx;
                particle->velocity.z = vz;
                particle->velocity.y = vy;
                particle->position.x += vx;
                particle->time = time - particle->time_step;
                particle->position.y += vy;
                particle->position.z += vz;
                particle->rotation_x = rx;
                particle->rotation_y = ry;
                ++particle;
            } else if (particle == first) {
                ++first;
                ++particle;
            } else {
                --end;
                *particle = *end;
            }
        } while (particle != end);

        batch->count = end - first;
        batch->first = first - batch->particles;
    }
}
