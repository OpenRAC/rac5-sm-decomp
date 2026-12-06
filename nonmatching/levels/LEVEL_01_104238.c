/* USA LEVEL_01.REL:0x104238 (200 bytes), representative placement.
 * GNU EE trial compiler and GNU EE assembler, default options.
 * Linked 192/200 bytes with 31 differing words,
 * first at +0x0. No matching credit.
 * Reopen with the lifetime of the float constants across the two
 * rand calls and the signed remainder schedule.
 */

typedef struct {
    char pad00[0x18];
    float spin;
} Particle;

extern int rand(void);
extern int func_0E4F40(Particle *particle);

void func_104238(Particle *particle)
{
    int divisor = 2;
    float spin = (float)rand() * 4.656612873077393e-10f;
    int direction;

    spin *= 0.058f;
    direction = rand() % divisor;
    spin += -0.029f;
    particle->spin = spin * ((float)direction * 2.0f - 1.0f) + 0.03f;
    func_0E4F40(particle);
}
