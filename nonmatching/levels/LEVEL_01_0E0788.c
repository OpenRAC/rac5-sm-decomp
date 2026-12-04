/* Updates the 84-byte particles and compacts expired records within each ring node.
 *
 * Isolated SN link: 496/528 bytes, first difference at +0x0.
 * Recover the record cursor and component lifetimes around the two copy routes before retrying the loop schedule.
 */
typedef struct {
    float life, life_step;
    float x, y, z;
    float vx, vy, vz;
    unsigned char reserved_20[0xC];
    float real, imag;
    float rotation_real, rotation_imag;
    float damping;
    unsigned char reserved_40[0x14];
} Particle;

typedef struct Node {
    struct Node *prev;
    struct Node *next;
    Particle *particles;
    unsigned short first, count;
} Node;

void func_0E0788(Node *head)
{
    Node *node;

    for (node = head->next; node != head; node = node->next) {
        Particle *first = node->particles + node->first;
        Particle *end = first + node->count;
        Particle *particle = first;

        do {
            float life = particle->life;

            if (life < 0.0f) {
                if (particle == first) {
                    ++first;
                    ++particle;
                } else {
                    --end;
                    *particle = *end;
                }
            } else {
                float real = particle->real;
                float imag = particle->imag;
                float vx = particle->vx * particle->damping;
                float vz = particle->vz * particle->damping;
                float next_real = particle->rotation_real * real
                                - particle->rotation_imag * imag;
                float next_imag = particle->rotation_real * imag
                                + particle->rotation_imag * real;

                particle->vx = vx;
                particle->vz = vz;
                particle->x += vx;
                particle->life = life - particle->life_step;
                particle->y += particle->vy;
                particle->z += vz;
                particle->real = next_real;
                particle->imag = next_imag;
                ++particle;
            }
        } while (particle != end);

        node->count = end - first;
        node->first = first - node->particles;
    }
}
