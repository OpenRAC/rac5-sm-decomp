/* RAC5 role
 * Symbol: func_106420
 * Name: DrawVisibleParts
 * Kind: descriptive
 * Subsystem: Graphics / Lightweight models
 * Confidence: high
 * Behavior: Opens a draw batch, walks the part lists of every group and
 *   skips disabled parts. Each part is tested as a sphere against five view
 *   planes with two margins and the result is stored in the part; a visible
 *   part gets a new draw record with its transform, the inverse length of one
 *   matrix axis and the global color scaled by its tint, and is submitted. The
 *   batch is closed at the end.
 * Evidence: func_02ACC8 and func_02AEC8 open and close the batch,
 *   func_029CF8 fills a 144-byte record taken from D_0017B278 and func_02AF10
 *   submits it. D_0014ADC0 holds the five planes and D_0015B710 points to the
 *   color word. The meaning of the second visibility bit is unknown.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x106420, LEVEL_21.REL + 0x106420; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x106420 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Plane;

typedef struct {
    unsigned char pad_00[0x60];
    Plane planes[5];
} Camera;

typedef struct RenderData RenderData;

typedef struct Part Part;

struct Part {
    Part *next;
    unsigned char pad_004[5];
    unsigned char disabled;
    unsigned char visibility;
    unsigned char pad_00B[0xB5];
    Vec3 center;
    unsigned char pad_0CC[0x30];
    unsigned char transform[0x18];
    Vec3 axis;
    unsigned char matrix[0x140];
    float radius;
    unsigned char pad_264[0xC];
    float tint;
    unsigned char pad_274[0x1C4];
    RenderData *render_data;
};

typedef struct {
    Part *first;
} PartList;

typedef struct Group Group;

struct Group {
    Group *next;
    unsigned char pad_04[8];
    PartList *parts;
};

typedef struct {
    unsigned char pad_00[0x18];
} DrawParameters;

typedef struct {
    int field_00;
    void *view;
} DrawContext;

typedef struct {
    unsigned char pad_00[8];
    Group *groups;
    unsigned char pad_0C[0x10];
    DrawParameters parameters;
    DrawContext context;
} Renderer;

typedef struct {
    unsigned char bytes[0x90];
} DrawRecord;

typedef struct {
    unsigned char pad_0000[0x1A9C];
    DrawRecord *next_record;
} DrawBuffer;

extern unsigned int *D_0015B710;
extern Camera *D_0014ADC0;
extern DrawBuffer D_0017B278;

extern float sqrtf(float x);
extern void func_02ACC8(DrawContext *context, DrawParameters *parameters);
extern void func_02AEC8(DrawContext *context, DrawParameters *parameters);
extern int func_060200(const Vec3 *center, float radius);
extern void func_029CF8(DrawRecord *record, DrawContext *context, void *transform, void *matrix,
                        unsigned int color, int view, float scale);
extern void func_02AF10(DrawRecord *records, int count, DrawContext *context,
                        DrawParameters *parameters, RenderData *data, int first);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline int TestSphere(const Camera *camera, const Vec3 *center, float near_radius,
                             float far_radius)
{
    float x = center->x;
    float y = center->y;
    float z = center->z;
    int visible = 3;
    const Plane *plane = camera->planes;
    const Plane *end = plane + 5;
    float near_limit = -near_radius;
    float far_limit = -far_radius;

    do {
        float distance = x * plane->x + y * plane->y + z * plane->z + plane->w;

        if (distance < far_limit)
            return 0;
        if (distance < near_limit)
            visible &= ~1;
        plane++;
    } while (plane != end);
    return visible;
}

static inline unsigned int PackColor(float red, float green, float blue)
{
    return 0xFF000000 | (int)blue << 16 | (int)green << 8 | (int)red;
}

static inline DrawRecord *NextRecord(DrawBuffer *buffer)
{
    return buffer->next_record++;
}

void func_106420(Renderer *renderer)
{
    unsigned int color = *D_0015B710;
    float red = (float)((int)(color & 0xFF) - 0xFF);
    float green = (float)((color >> 8) & 0xFF);
    float blue = (float)((color >> 16) & 0xFF);
    Group *group;
    Part *part;

    func_02ACC8(&renderer->context, &renderer->parameters);
    for (group = renderer->groups; group != 0; group = group->next) {
        for (part = group->parts->first; part != 0; part = part->next) {
            float radius;
            int visible;

            if (part->disabled)
                continue;
            radius = part->radius * 3.5f;
            visible = TestSphere(D_0014ADC0, &part->center, radius, part->radius * 7.0f);
            part->visibility = visible;
            if (visible & 1) {
                float tint = part->tint;
                DrawRecord *record = NextRecord(&D_0017B278);
                unsigned int packed = PackColor(red * tint + 255.0f, green * tint, blue * tint);
                float length = Sqrt(part->axis.x * part->axis.x + part->axis.y * part->axis.y
                                  + part->axis.z * part->axis.z);
                float inverse = 1.0f / length;
                int view = func_060200(&part->center, radius);

                func_029CF8(record, &renderer->context, part->transform, part->matrix, packed, view,
                            inverse);
                func_02AF10(record, 1, &renderer->context, &renderer->parameters,
                            part->render_data, 0);
            }
        }
    }
    func_02AEC8(&renderer->context, &renderer->parameters);
}
