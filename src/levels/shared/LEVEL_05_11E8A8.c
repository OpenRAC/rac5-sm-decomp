/* RAC5 role
 * Symbol: func_11E8A8
 * Name: AdvanceBallisticPath
 * Kind: descriptive
 * Subsystem: Projectiles / Path
 * Confidence: high
 * Behavior: Moves along the curve velocity * t + half gravity * t * t by a
 *   distance. It starts at the stored step number times the step time, adds
 *   the given distance to the stored remainder, and walks whole steps until
 *   the remainder is shorter than the next piece or the end time is passed.
 *   The returned time is interpolated inside the last piece and limited to the
 *   end time; the path keeps the step number and the new remainder. The start
 *   parameter is not used.
 * Evidence: The accepted caller at LEVEL_05:0x181D68 passes a bomb's
 *   velocity, a gravity vector, a speed of 2.5 and the bomb's flight time, and
 *   uses the result as the time of the new position. The curve formula and the
 *   square root of the squared step vector are in the code.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x11E8A8, LEVEL_15.REL + 0x0E83E0,
 *   LEVEL_21.REL + 0x0E83E0; 3 complete USA placements share this behavior
 */

/* LEVEL_05.REL:0x11E8A8 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float steps;
    float travelled;
} Path;

extern float sqrtf(float x);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

float func_11E8A8(Path *path, const Vec3 *velocity, const Vec3 *gravity, float speed, float start, float end, float scale)
{
    float vx = velocity->x;
    float vy = velocity->y;
    float vz = velocity->z;
    float gx = gravity->x * 0.5f;
    float gy = gravity->y * 0.5f;
    float gz = gravity->z * 0.5f;
    float t = path->steps * scale;
    float t2 = t * t;
    float x = vx * t + gx * t2;
    float y = vy * t + gy * t2;
    float z = vz * t + gz * t2;
    float travelled = path->travelled + speed;
    float steps = path->steps;
    float next_x;
    float next_y;
    float next_z;
    float distance;
    float result;

    for (;;) {
        t += scale;
        t2 = t * t;
        next_x = vx * t + gx * t2;
        next_y = vy * t + gy * t2;
        next_z = vz * t + gz * t2;
        distance = Sqrt((next_x - x) * (next_x - x) + (next_y - y) * (next_y - y) + (next_z - z) * (next_z - z));
        if (travelled < distance) {
            result = t + scale * (travelled / distance - 1.0f);
            if (end < result) {
                travelled -= distance * (result - end) / scale;
                result = end;
            }
            break;
        }
        if (end < t) {
            travelled -= distance * (t - end) / scale;
            result = end;
            break;
        }
        travelled -= distance;
        x = next_x;
        y = next_y;
        z = next_z;
        steps += 1.0f;
    }
    path->steps = steps;
    path->travelled = travelled;
    return result;
}
