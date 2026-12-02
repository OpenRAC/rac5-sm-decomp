/* Project the ray direction and scale the box extents before the slab test. */
extern int func_11B748(float *out, const float *center, const float *direction,
                       const float *origin, const float *extent, const float *axis_x,
                       const float *axis_y, const float *axis_z, float limit);

int func_11C068(float *out, const float *center, const float *direction,
                const float *origin, const float *extent, const float *axis_x,
                const float *axis_y, const float *axis_z, float limit, float scale)
{
    float projected[3];
    float scaled[3];

    projected[0] = direction[0] * axis_x[0] + direction[1] * axis_x[1] + direction[2] * axis_x[2];
    projected[1] = direction[0] * axis_y[0] + direction[1] * axis_y[1] + direction[2] * axis_y[2];
    projected[2] = direction[0] * axis_z[0] + direction[1] * axis_z[1] + direction[2] * axis_z[2];
    scaled[0] = scale * extent[0];
    scaled[1] = scale * extent[1];
    scaled[2] = scale * extent[2];
    return func_11B748(out, center, projected, origin, scaled, axis_x, axis_y, axis_z, limit);
}
