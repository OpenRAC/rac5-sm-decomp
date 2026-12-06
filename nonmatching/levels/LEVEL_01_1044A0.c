/* USA LEVEL_01.REL:0x1044A0 (164 bytes), representative placement.
 * Pinned compiler, GNU EE assembler, -fno-schedule-insns.
 * Linked 152/164 bytes with 31 differing words,
 * first at +0x14. No matching credit.
 * Reopen with the vector-copy schedule and the float temporaries
 * used for the effect call.
 */

typedef struct {
    float x, y, z;
} Vector;

typedef struct Particle {
    char pad00[0xC];
    Vector position;
} Particle;

extern char D_00217E88[];
extern char D_00217E98[];
extern int func_104300(Particle *particle);
extern void func_0EA8B0(int kind, int position, int first, int color,
                         int mode, int second, int count, int enabled,
                         float width, float lifetime, float scale, float angle);

void func_1044A0(Particle *particle)
{
    if (func_104300(particle) != 0) {
        Vector point;
        point.x = particle->position.x;
        point.y = particle->position.y;
        point.z = particle->position.z;
        point.y += 0.0f;
        func_0EA8B0(2, (int)&point, (int)D_00217E88, 0xC04080FFU,
                    0, (int)D_00217E98, 3, 1, 0.08f, 1.5f, 0.9f, 0.0f);
    }
}
