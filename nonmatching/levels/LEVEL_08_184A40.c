/* LEVEL_08.REL:0x184A40.
 * Sorts angular clearance endpoints, then tests unblocked candidates in that order.
 * pinned / gnu-ee-trial links 816 of 788 bytes.
 * 148 differing words, first at +0x8.
 * The fourth position word is unwritten before the retail position check.
 * Reopen by reviewing the following condition.
 * Determine whether consumers observe the unwritten fourth position component and measure the angle-loop lifetimes.
 */
extern float fmodf(float, float);
extern float cosf(float);
extern float sinf(float);
extern void qsort(void *, unsigned int, unsigned int,
                  int (*)(const void *, const void *));
extern int func_185450(const void *, const void *);
extern int func_0311F0(unsigned char *, float *, int, float);

struct Contact {
    void *actor;
    unsigned char *constraint;
};

static __inline__ float wrap_angle(float a)
{
    const float pi = 3.1415927410125732421875f;
    const float period = 6.283185482025146484375f;
    float angle = fmodf(a, period);

    if (angle < -pi)
        angle += period;
    else if (angle >= pi)
        angle -= period;
    return angle;
}

int func_184A40(struct Contact *contact, float *angles, unsigned int count,
                 unsigned int index, const float *origin, float radius)
{
    const float clearance = 0.785398185253143310546875f;
    float endpoints[24];
    float centers[12];
    float position[4];
    float base = angles[index];
    unsigned int i;
    unsigned int j;

    for (i = 0; i < count; ++i) {
        float relative = angles[i] - base;

        endpoints[2*i] = wrap_angle(relative + clearance);
        endpoints[2*i + 1] = wrap_angle(relative - clearance);
        centers[i] = wrap_angle(relative);
    }
    qsort(endpoints, 2 * count, sizeof(endpoints[0]), func_185450);

    for (i = 0; i < 2 * count; ++i) {
        float heading;

        for (j = 0; j < count; ++j)
            if (fabsf(centers[j] - endpoints[i]) < clearance)
                break;
        if (j != count)
            continue;

        heading = endpoints[i] + base;
        position[0] = origin[0] + radius * cosf(heading);
        position[1] = origin[1];
        position[2] = origin[2] + radius * sinf(heading);
        if (func_0311F0(contact->constraint, position, 1, 0.75f)) {
            angles[index] = heading;
            ((float *)contact->constraint)[0] = position[0];
            ((float *)contact->constraint)[1] = position[2];
            return 1;
        }
    }
    return 0;
}
