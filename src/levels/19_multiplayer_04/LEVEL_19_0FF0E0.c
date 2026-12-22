/* RAC5 role
 * Symbol: func_0FF0E0
 * Name: BoundAcceleratedSphere
 * Kind: descriptive
 * Subsystem: Vector math / Bounding box
 * Confidence: high
 * Behavior: Sets the minimum and maximum corners to the box around a sphere
 *   at the start position. It then grows the box with func_0FB7B8 to hold the
 *   sphere at the turning time -(v.a)/(a.a), when that time lies strictly
 *   between zero and the duration, and at the end of the duration. Positions
 *   follow p + v*t + a*t*t/2.
 * Evidence: The three component formulas and the two calls to func_0FB7B8,
 *   which takes the lower and upper box corners with a centre and radius,
 *   establish the path and the box. The callers that use the box are not
 *   reviewed here.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x0FF0E0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x0FF0E0 */
typedef struct {
    float x, y, z;
} Vec3;

extern void func_0FB7B8(Vec3 *minimum, Vec3 *maximum, const Vec3 *center, float radius);

void func_0FF0E0(Vec3 *minimum, Vec3 *maximum, const Vec3 *position,
                 const Vec3 *velocity, const Vec3 *acceleration, float radius, float duration)
{
    float px = position->x, py = position->y, pz = position->z;
    float vx = velocity->x, vy = velocity->y, vz = velocity->z;
    float ax = acceleration->x, ay = acceleration->y, az = acceleration->z;
    Vec3 point;
    float t = -(vx * ax + vy * ay + vz * az) /
               (ax * ax + ay * ay + az * az);

    minimum->x = position->x - radius;
    minimum->y = position->y - radius;
    minimum->z = position->z - radius;
    maximum->x = position->x + radius;
    maximum->y = position->y + radius;
    maximum->z = position->z + radius;
    if (0.0f < t && t < duration) {
        float half_t2 = t * 0.5f * t;
        point.x = px + vx * t + ax * half_t2;
        point.y = py + vy * t + ay * half_t2;
        point.z = pz + vz * t + az * half_t2;
        func_0FB7B8(minimum, maximum, &point, radius);
    }
    {
        float half_t2 = duration * 0.5f * duration;
        point.x = px + vx * duration + ax * half_t2;
        point.y = py + vy * duration + ay * half_t2;
        point.z = pz + vz * duration + az * half_t2;
        func_0FB7B8(minimum, maximum, &point, radius);
    }
}
