/* USA LEVEL_01.REL, 0x06C160. Update the three-axis response and
 * enqueue presentation records in the twelve-entry ring. */
typedef struct {
    float x, y, z;
} ResponsePoint;

typedef struct {
    float position[3];
    float response[3];
    short time, reserved_1a;
    float scale, limit;
} Presentation;

typedef struct {
    Presentation records[12];
    float origin[3];
    float position[3];
    float step[3];
    unsigned char reserved_1d4[0x24];
    float phase;
    float record_time;
    unsigned char active, marked, reserved_202, display_index;
    unsigned char write_index, next_index, count, delay;
} Response;

extern float D_001EF29C;
extern float D_0020F080[3];
extern void func_06BDE8(Response *);
extern void func_06C0E8(Response *, Presentation *, const ResponsePoint *);

static __inline__ int response_steps(void)
{
    int n = (int)(D_001EF29C * 59.998802185058594f);

    return n < 2 ? n : 2;
}

static __inline__ void advance_axis(float *position, float *step, float target)
{
    float gain = D_0020F080[0];
    float damping = D_0020F080[1];
    float limit = D_0020F080[2];
    int n = response_steps();

    for (; n > 0; --n) {
        float next = (target - *position) * gain - *step * damping;

        *step = next;
        if (limit < next)
            *step = limit;
        else if (next < -limit)
            *step = -limit;
        *position += *step;
    }
}

void func_06C160(Response *response, const ResponsePoint *origin,
                 const ResponsePoint *target, int enabled)
{
    response->marked = 0;
    if (enabled) {
        if (!response->active) {
            func_06BDE8(response);
            response->active = 1;
        }

        response->phase += 0.009765625f;
        if (1.0f < response->phase)
            response->phase -= 1.0f;
        response->record_time += 0.0488281287252903f;
        response->origin[0] = origin->x;
        response->origin[1] = origin->y;
        response->origin[2] = origin->z;

        advance_axis(&response->position[0], &response->step[0], target->x);
        advance_axis(&response->position[1], &response->step[1], target->y);
        advance_axis(&response->position[2], &response->step[2], target->z);
        if (!response->delay) {
            if (response->count == 12) {
                response->write_index = response->next_index;
                response->next_index = (response->next_index + 1) % 12;
            } else {
                ++response->count;
                response->write_index = (response->write_index + 1) % 12;
            }
            func_06C0E8(response, &response->records[response->write_index], origin);
            response->delay = 2;
        }
        --response->delay;
    } else if (response->active) {
        func_06C0E8(response, &response->records[response->write_index], origin);
        response->active = 0;
    }

    response->display_index = (response->display_index + 11) % 12;
    if (response->count < 2)
        response->display_index = 255;
    else if (response->display_index >= response->count)
        response->display_index = response->write_index;
}

/* Local linked comparison at LEVEL_01: 980 of 1000 bytes, 223 differing words, first at +0x0.
 * Resolve the forwarding caller's third and fourth arguments before revisiting the per-axis step loop.
 */
