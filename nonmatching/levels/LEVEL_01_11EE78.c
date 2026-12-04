/* The divpad build fills the 504-byte body. The local-link comparison has 14
 * differing words from 0x124 at the representative placement. Reopen when
 * the product and acceleration temporaries in the interior hit path are known. */
typedef struct {
    float x, y, z;
} Vec3;

extern void func_11B090(Vec3 *minimum, Vec3 *maximum, const Vec3 *point, float radius);

void func_11EE78(Vec3 *minimum, Vec3 *maximum, const Vec3 *position,
                 const Vec3 *velocity, const Vec3 *acceleration, float radius, float duration)
{
    float px = position->x, py = position->y, pz = position->z;
    float vx = velocity->x, vy = velocity->y, vz = velocity->z;
    float ax = acceleration->x, ay = acceleration->y, az = acceleration->z;
    Vec3 point;
    float half_t_squared;
    float t = -(vx * ax + vy * ay + vz * az) /
               (ax * ax + ay * ay + az * az);

    minimum->x = position->x - radius;
    minimum->y = position->y - radius;
    minimum->z = position->z - radius;
    maximum->x = position->x + radius;
    maximum->y = position->y + radius;
    maximum->z = position->z + radius;
    if (0.0f < t && t < duration) {
        half_t_squared = (t * 0.5f) * t;
        point.x = px + vx * t + ax * half_t_squared;
        point.y = py + vy * t + ay * half_t_squared;
        point.z = pz + vz * t + az * half_t_squared;
        func_11B090(minimum, maximum, &point, radius);
    }
    half_t_squared = (duration * 0.5f) * duration;
    point.x = px + vx * duration + ax * half_t_squared;
    point.y = py + vy * duration + ay * half_t_squared;
    point.z = pz + vz * duration + az * half_t_squared;
    func_11B090(minimum, maximum, &point, radius);
}
