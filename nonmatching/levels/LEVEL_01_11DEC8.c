/*
 * USA LEVEL_01.REL 0x11DEC8 through 0x11E140 (exclusive).
 * Pinned -O2 -G0 isolated link: 604 of 632 bytes by size,
 * 150 differing words, first differing word at +0x0.
 * Recover the branch form used for the first slab test by comparing the
 * mixed GPR/FPR caller with the compiler's emitted prologue.
 */
/* Tests a swept segment against the three bounds axes and their cross axes. */
extern float fabsf(float);

static __inline__ float dot3(float x, float y, float z, const float *axis)
{
    return x * axis[0] + y * axis[1] + z * axis[2];
}

int func_11DEC8(const float *lower, const float *upper, const float *x_axis,
                const float *y_axis, const float *z_axis, const float *origin,
                const float *start, const float *direction, float length,
                float axis_scale, float margin)
{
    float dx, dy, dz;
    float x, y, z;
    float px, py, pz;
    float vx, vy, vz;
    float rx, ry, rz;
    float ax, ay, az;

    length *= 0.5f;
    axis_scale *= 0.5f;
    dx = direction[0] * length;
    dy = direction[1] * length;
    dz = direction[2] * length;
    x = (start[0] + dx) - origin[0];
    y = (start[1] + dy) - origin[1];
    z = (start[2] + dz) - origin[2];

    px = dot3(x, y, z, x_axis) - (lower[0] + upper[0]) * axis_scale;
    vx = dot3(dx, dy, dz, x_axis);
    ax = fabsf(vx);
    rx = (upper[0] - lower[0]) * axis_scale + margin;
    if (fabsf(px) - ax > rx)
        return 0;

    py = dot3(x, y, z, y_axis) - (lower[1] + upper[1]) * axis_scale;
    vy = dot3(dx, dy, dz, y_axis);
    ay = fabsf(vy);
    ry = (upper[1] - lower[1]) * axis_scale + margin;
    if (fabsf(py) - ay > ry)
        return 0;

    pz = dot3(x, y, z, z_axis) - (lower[2] + upper[2]) * axis_scale;
    vz = dot3(dx, dy, dz, z_axis);
    az = fabsf(vz);
    rz = (upper[2] - lower[2]) * axis_scale + margin;
    if (fabsf(pz) - az > rz)
        return 0;

    if (fabsf(vy * pz - vz * py) > ry * az + rz * ay)
        return 0;
    if (fabsf(vz * px - vx * pz) > rx * az + rz * ax)
        return 0;
    if (fabsf(vx * py - vy * px) > rx * ay + ry * ax)
        return 0;
    return 1;
}
