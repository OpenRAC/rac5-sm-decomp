/* USA LEVEL_01.REL, 0x07B460. Classify a sphere against the active clip data. */
typedef struct {
    float x, y, z, radius;
} ClipSphere;

extern char *D_001F6140;

int func_07B460(const ClipSphere *sphere)
{
    const float *volume = (const float *)D_001F6140;
    float distance = volume[40] * sphere->x + volume[41] * sphere->y
                   + volume[42] * sphere->z + volume[43];
    float radius = sphere->radius;
    int result = 2;
    unsigned int i;
    const float *x, *y, *z, *bias;

    if (distance < -radius)
        return 0;
    if (-radius < distance && distance < radius)
        return 3;

    x = volume + 24;
    y = volume + 25;
    z = volume + 26;
    bias = volume + 27;

    for (i = 0; i < 4; ++i, x += 4, y += 4, z += 4, bias += 4) {
        distance = *x * sphere->x + *y * sphere->y + *z * sphere->z + *bias;
        if (distance < -radius)
            return 0;
        if (-radius < distance && distance < radius)
            result = 1;
    }

    if (result == 1) {
        x = volume;
        y = volume + 1;
        z = volume + 2;
        bias = volume + 3;
        for (i = 0; i < 4; ++i, x += 4, y += 4, z += 4, bias += 4) {
            distance = *x * sphere->x + *y * sphere->y + *z * sphere->z + *bias;
            if (distance < radius)
                return 0;
        }
    }
    return result;
}

/* Local linked comparison at LEVEL_01: 404 of 432 bytes, 67 differing words, first at +0x8.
 * Resolve the clip-plane slot per placement and recover the initial load order.
 */
