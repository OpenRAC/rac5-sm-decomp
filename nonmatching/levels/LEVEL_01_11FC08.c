/* Find the first contact with an infinite cylinder along a quadratic trajectory. */
typedef struct {
    float x, y, z;
} Vec3;

extern float sqrtf(float value);
extern float fabsf(float value);
extern int func_122928(float cubic, float quadratic, float linear,
                       float constant, float *roots);

static inline float dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline void perpendicular_basis(Vec3 *u, Vec3 *v, const Vec3 *axis)
{
    float z_sq = axis->z * axis->z;
    float x_sq = axis->x * axis->x;
    float len_sq = x_sq + z_sq;

    if (len_sq > 2.384185791015625e-7f) {
        float len = sqrtf(len_sq);
        float inv = 1.0f / len;

        u->z = -axis->x * inv;
        u->x = axis->z * inv;
        u->y = 0.0f;
        v->x = axis->y * u->z;
        v->y = len;
        v->z = -axis->y * u->x;
    } else {
        float len = sqrtf(axis->y * axis->y + z_sq);
        float inv = 1.0f / len;

        v->x = 0.0f;
        v->y = axis->z * inv;
        v->z = -axis->y * inv;
        u->x = len;
        u->y = v->z * axis->x;
        u->z = -v->y * axis->x;
    }
}


int func_11FC08(float *hit_time, float *hit_height, const Vec3 *position,
                const Vec3 *velocity, const Vec3 *acceleration, const Vec3 *center,
                const Vec3 *axis, float max_time, float radius)
{
    Vec3 u, v, delta;
    float position_u, position_v, velocity_u, velocity_v, acceleration_u, acceleration_v;
    float axial_position, axial_velocity, axial_acceleration;
    float acceleration_sq, velocity_sq, position_sq, position_velocity, radius_sq;
    float t, height;

    perpendicular_basis(&u, &v, axis);
    delta.x = position->x - center->x;
    delta.y = position->y - center->y;
    delta.z = position->z - center->z;
    acceleration_u = dot(acceleration, &u);
    acceleration_v = dot(acceleration, &v);
    velocity_u = dot(velocity, &u);
    velocity_v = dot(velocity, &v);
    position_u = dot(&delta, &u);
    position_v = dot(&delta, &v);
    axial_position = dot(&delta, axis);
    axial_velocity = dot(velocity, axis);
    axial_acceleration = dot(acceleration, axis);
    acceleration_sq = acceleration_u * acceleration_u + acceleration_v * acceleration_v;
    velocity_sq = velocity_u * velocity_u + velocity_v * velocity_v;
    position_sq = position_u * position_u + position_v * position_v;
    position_velocity = position_u * velocity_u + position_v * velocity_v;
    radius_sq = radius * radius;

    if (fabsf(acceleration_sq) < 6.103515625e-5f) {
        if (velocity_sq < 2.384185791015625e-7f) {
            if (radius_sq < position_sq)
                return 0;
            t = 0.0f;
        } else {
            float disc = position_velocity * position_velocity - velocity_sq * (position_sq - radius_sq);
            float root, inv, midpoint, span, first, last;

            if (disc < 0.0f)
                return 0;
            root = sqrtf(disc);
            inv = 1.0f / velocity_sq;
            midpoint = -position_velocity * inv;
            span = root * inv;
            last = midpoint + span;
            first = midpoint - span;
            if (0.0f <= first && first <= max_time)
                t = first;
            else if (0.0f <= last && last <= max_time)
                t = last;
            else
                return 0;
        }
    } else {
        float roots[4];
        float k = (1.0f / acceleration_sq) * 4.0f;
        float cubic = velocity_u * acceleration_u + velocity_v * acceleration_v;
        float quadratic = position_u * acceleration_u + position_v * acceleration_v + velocity_sq;
        float linear = position_velocity + position_velocity;
        float constant = position_sq - radius_sq;
        int count = func_122928(k * cubic, k * quadratic, k * linear, k * constant, roots);
        int i;

        t = 1.0e30f;
        for (i = 0; i < count; ++i) {
            float root = roots[i];

            if (0.0f <= root && root <= max_time && root < t)
                t = root;
        }
        if (t == 1.0e30f)
            return 0;
    }

    height = (axial_position + axial_velocity * t) + ((axial_acceleration * 0.5f) * t) * t;

    *hit_time = t;
    *hit_height = height;
    return 1;
}
