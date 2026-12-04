/* Updates the 72-byte particles and compacts expired records within each ring node.
 *
 * Isolated SN link: 616/600 bytes, first difference at +0x10.
 * Test recovering the decremented lifetime as a signed temporary before the survival branch.
 */
typedef struct {
    float x, y, z;
    float vx, vy, vz;
    unsigned char reserved_18[2];
    signed char alpha_step;
    unsigned char delay;
    unsigned short life;
    unsigned short alpha_start;
    unsigned int color;
    float phase;
    float real, imag;
    float rotation_real, rotation_imag;
    float phase_step;
    float gravity;
    float damping;
    unsigned int reserved_44;
} Particle;

typedef struct Node {
    struct Node *prev;
    struct Node *next;
    Particle *particles;
    unsigned short first, count;
} Node;

void func_0E3AE8(Node *head)
{
    Node *node;

    for (node = head->next; node != head; node = node->next) {
        Particle *first = node->particles + node->first;
        Particle *end = first + node->count;
        Particle *particle = first;

        do {
            if (particle->delay != 0) {
                --particle->delay;
                ++particle;
            } else if (particle->life <= 1) {
                if (particle == first) {
                    ++first;
                    particle = first;
                } else {
                    --end;
                    *particle = *end;
                }
            } else {
                float y_speed;
                float real, imag;

                --particle->life;
                if (particle->life < particle->alpha_start) {
                    int alpha = (int)(particle->color >> 24) - particle->alpha_step;
                    if (alpha <= 0)
                        alpha = 0;
                    particle->color = (particle->color & 0xFFFFFFu)
                                    | (unsigned int)alpha << 24;
                }
                particle->y += particle->vy;
                y_speed = particle->vy - particle->gravity;
                particle->x += particle->vx;
                particle->z += particle->vz;
                particle->vx *= particle->damping;
                particle->vz *= particle->damping;
                if (0.0f < y_speed)
                    y_speed *= particle->damping;
                particle->vy = y_speed;

                real = particle->real;
                imag = particle->imag;
                particle->phase += particle->phase_step;
                particle->real = particle->rotation_imag * real
                               + particle->rotation_real * imag;
                particle->imag = particle->rotation_imag * imag
                               - particle->rotation_real * real;
                ++particle;
            }
        } while (particle != end);

        node->count = end - first;
        node->first = first - node->particles;
    }
}
