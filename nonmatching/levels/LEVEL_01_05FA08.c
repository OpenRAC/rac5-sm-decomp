/* USA LEVEL_01.REL, 0x05FA08. Probe nearby objects with the position and
 * direction of the camera query. */
typedef struct {
    float x, y, z;
} CameraPoint;

typedef struct ProbeObject ProbeObject;

typedef struct {
    unsigned char reserved[0x20];
    int (*event)(ProbeObject *, int, int, CameraPoint *, float,
                 CameraPoint *, void *);
} ProbeEvents;

struct ProbeObject {
    unsigned char reserved[0x30];
    CameraPoint position;
    unsigned char reserved_3c[4];
    ProbeEvents *events;
};

typedef struct {
    unsigned char reserved[0x30];
    CameraPoint position;
    unsigned char reserved_3c[0x59C - 0x3C];
    void *camera_transform;
} CameraQuery;

typedef struct {
    unsigned char reserved[0x12C];
    float range;
    unsigned char reserved_130[0x16C - 0x130];
    void *active_camera;
} CameraQueryGlobals;

extern CameraQueryGlobals D_00238F78;
extern unsigned int func_01C3E8(ProbeObject **, int, CameraPoint *, int,
                                int, int, int, float);
extern float sqrtf(float);

int func_05FA08(CameraQuery *query)
{
    ProbeObject *hits[16];
    CameraPoint origin;
    CameraPoint position;
    CameraPoint direction;
    CameraQueryGlobals *globals = &D_00238F78;
    unsigned int count, i;

    origin.x = query->position.x;
    origin.y = query->position.y;
    origin.y += 0.75f;
    origin.z = query->position.z;
    count = func_01C3E8(hits, 16, &origin, 0x129, 0x101, 0x36, 1,
                         globals->range);
    for (i = 0; i < count; ++i) {
        ProbeObject *hit = hits[i];
        float square;
        int result;

        if ((void *)hit == query->camera_transform ||
            (void *)hit == globals->active_camera)
            continue;
        if (!hit->events->event)
            continue;

        position.x = hit->position.x;
        position.y = hit->position.y;
        position.z = hit->position.z;
        direction.x = position.x - origin.x;
        direction.y = position.y - origin.y;
        direction.z = position.z - origin.z;
        square = direction.x * direction.x + direction.y * direction.y
               + direction.z * direction.z;
        if (!(square < 0.0000002384185791015625f)) {
            float scale = 1.0f / sqrtf(square);

            direction.x *= scale;
            direction.z *= scale;
            direction.y *= scale;
        }

        result = hit->events->event(hit, 1, 1, &position, 5.0f, &direction,
                                    globals->active_camera);
        if ((unsigned int)result - 2U < 2U)
            return 1;
    }

    return 0;
}

/* Local linked comparison at LEVEL_01: 484 of 496 bytes, 120 differing words, first at +0x4.
 * Verify the callback producer and the vector lifetimes around the sqrtf call.
 */
