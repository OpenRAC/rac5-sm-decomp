/* USA LEVEL_01.REL 0x12F438, retained for matching review.
 * The division-padding profile links 2436 of 2568 bytes and first differs at byte +0x2.
 * Trace allocation result lifetimes at the shared emission path and move the
 * fixed and randomized fade paths into their original control-flow shape.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float u, v;
    char reserved_08[8];
    float rgba[4];
    Vec3 position;
    char reserved_2C[4];
} Vertex;

typedef struct {
    Vertex vertices[3];
} Triangle;

typedef struct {
    Vec3 center;
    float reserved_0C;
} TriangleCenter;

typedef struct {
    const char *outline;
    int outline_length;
    const unsigned char *frame_segments;
    unsigned int frames;
    unsigned int segment_limit;
    unsigned int first_frame;
    unsigned int fade_frames;
    int second_fade_min;
    int second_fade_max;
} Effect;

typedef struct {
    short primary_kind;
    short shadow_kind;
    short primary_material;
    short shadow_material;
    short primary_opacity;
    unsigned short shadow_opacity;
    unsigned short primary_color;
    unsigned short shadow_color;
} Style;

typedef struct {
    char reserved_00[0x74];
    unsigned short kind;
    char reserved_76[0x0E];
    unsigned short alternate_kind;
    char reserved_86[0x72];
} Material;

typedef struct {
    Vec3 origin;
    float scale;
    unsigned short triangle_count;
    unsigned char flags;
    char reserved_13;
    Material *material;
    TriangleCenter *centers;
    Triangle *triangles;
} Packet;

typedef struct {
    float transform[16];
} RenderTransform;

extern const Effect D_00218310[];
extern const Style D_00218290[];
typedef struct {
    unsigned short kind;
    unsigned short reserved_02;
} KindEntry;

extern const KindEntry D_00297DC0[];
extern Material D_003519E0[];
extern const float D_00217DC0[];

extern float func_07CA90(void *object);
extern unsigned int func_1EB278(float input);
extern int rand(void);
extern void *func_08FED0(unsigned int size);
extern int func_08FF10(int amount);
extern void func_08FF60(float *out, const char *triangles, int count);
extern void func_130FE8(float x, float y, Triangle *triangles, const char *outline,
                        unsigned int segments, unsigned int opacity, unsigned int color);
extern void func_08F380(RenderTransform *transform, int packet, unsigned char a,
                        unsigned char b, unsigned char view);
extern unsigned char func_001050(int index);
extern char *func_0011D8(void);

void func_12F438(short *fade_frames, void *owner, RenderTransform *transform,
                 int effect_index, int style_index)
{
    const Effect *effect = &D_00218310[effect_index];
    const Style *style = &D_00218290[style_index];
    float frame = func_07CA90(transform) * 30.0f;
    unsigned int last_frame = effect->first_frame + effect->frames - 1;
    unsigned int count;
    Packet *primary;
    Packet *shadow;
    TriangleCenter *centers, *shadow_centers;
    Triangle *triangles, *shadow_triangles;
    const float *view;
    Vec3 shadow_offset;
    unsigned int color;
    Material *material;
    unsigned short kind;
    unsigned int triangle;

    if (!((float)effect->first_frame < frame)) {
        return;
    }

    if (frame < (float)last_frame) {
        unsigned int whole = func_1EB278(frame);
        unsigned int offset = whole - effect->first_frame;
        float fraction = frame - (float)whole;
        unsigned int requested = func_1EB278(fraction * effect->frame_segments[offset + 1] +
                                       (1.0f - fraction) * effect->frame_segments[offset] + 0.5f);
        unsigned int segments = requested < effect->segment_limit ? requested : effect->segment_limit;
        const char *outline;

        count = segments * 4;
        primary = func_08FED0(0x20);
        centers = func_08FED0(segments * 0x40);
        triangles = (Triangle *)func_08FF10(segments * 0x240);
        if (!primary || !centers || !triangles) {
            return;
        }

        outline = effect->outline + (requested - segments) * 0x20;
        func_130FE8(0.0f, 1.0f, triangles, outline, segments,
                    (unsigned char)style->primary_opacity, style->primary_color);
        func_130FE8(1.0f, 0.0f, triangles + segments * 2, outline, segments,
                    (unsigned char)style->primary_opacity, style->primary_color);
    } else {
        unsigned int first_segments = 0;
        unsigned int second_segments = 0;
        unsigned int first_opacity = 0;
        unsigned int second_opacity = 0;
        float elapsed = frame - (float)last_frame;
        float fraction;

        if (*fade_frames < 0) {
            int range = effect->second_fade_max - effect->second_fade_min;
            int duration = effect->second_fade_min;

            if (range != 0) {
                duration += rand() % range;
            }
            *fade_frames = (short)duration;
        }

        fraction = 1.0f - elapsed / (float)effect->fade_frames;
        if (0.0f < fraction) {
            first_opacity = (unsigned char)(int)(fraction * style->primary_opacity + 0.5f);
            first_segments = func_1EB278(fraction * (float)effect->segment_limit + 0.5f);
        }
        fraction = 1.0f - elapsed / (float)*fade_frames;
        if (0.0f < fraction) {
            second_opacity = (unsigned char)(int)(fraction * style->primary_opacity + 0.5f);
            second_segments = func_1EB278(fraction * (float)effect->segment_limit + 0.5f);
        }

        count = (first_segments + second_segments) * 2;
        if (count == 0) {
            *fade_frames = -1;
            return;
        }
        primary = func_08FED0(0x20);
        centers = func_08FED0(count * 0x10);
        triangles = (Triangle *)func_08FF10(count * 0x90);
        if (!primary || !centers || !triangles) {
            return;
        }
        if (first_segments) {
            const char *outline = effect->outline +
                                  (effect->outline_length * 0x10 - ((int)first_segments + 1) * 0x20);

            func_130FE8(0.0f, 1.0f, triangles, outline, first_segments,
                        first_opacity, style->primary_color);
        }
        if (second_segments) {
            const char *outline = effect->outline +
                                  (effect->outline_length * 0x10 - ((int)second_segments + 1) * 0x20);

            func_130FE8(1.0f, 0.0f, triangles + first_segments * 2, outline,
                        second_segments, second_opacity, style->primary_color);
        }
    }

    func_08FF60((float *)centers, (const char *)triangles, count);
    material = &D_003519E0[style->primary_material];
    primary->material = material;
    kind = D_00297DC0[style->primary_kind].kind;
    material->alternate_kind = kind;
    material->kind = kind;
    primary->origin = triangles[0].vertices[0].position;
    primary->triangle_count = count;
    primary->triangles = triangles;
    primary->centers = centers;
    primary->scale = 1.0f;
    func_08F380(transform, (int)primary, 0, 0, 0);
    if (func_001050(1)) {
        func_08F380(transform, (int)primary, 0, 0, 1);
    }

    shadow = func_08FED0(0x20);
    shadow_centers = func_08FED0(count * 0x10);
    shadow_triangles = (Triangle *)func_08FF10(count * 0x90);
    if (!shadow || !shadow_centers || !shadow_triangles) {
        return;
    }

    shadow->origin = primary->origin;
    shadow->flags = primary->flags;
    shadow->triangle_count = primary->triangle_count;
    view = func_0011D8() ? (const float *)func_0011D8() : D_00217DC0;
    shadow_offset.x = view[8] * -0.05f;
    shadow_offset.y = view[9] * -0.05f + 0.025f;
    shadow_offset.z = view[10] * -0.05f;
    color = style->shadow_color | (style->shadow_opacity & 0xFu) << 12;

    for (triangle = 0; triangle < count; ++triangle) {
        int vertex;

        shadow_centers[triangle].center = centers[triangle].center;
        for (vertex = 0; vertex < 3; ++vertex) {
            const Vertex *source = &triangles[triangle].vertices[vertex];
            Vertex *destination = &shadow_triangles[triangle].vertices[vertex];

            destination->rgba[0] = (float)(color & 0xF) * 16.0f;
            destination->rgba[1] = (float)((color >> 4) & 0xF) * 16.0f;
            destination->rgba[2] = (float)((color >> 8) & 0xF) * 16.0f;
            destination->rgba[3] = (float)(color >> 12) * 8.0f;
            destination->position.x = source->position.x + shadow_offset.x;
            destination->position.y = source->position.y + shadow_offset.y;
            destination->position.z = source->position.z + shadow_offset.z;
            destination->u = source->u;
            destination->v = source->v;
        }
    }

    material = &D_003519E0[style->shadow_material];
    shadow->material = material;
    kind = D_00297DC0[style->shadow_kind].kind;
    material->alternate_kind = kind;
    material->kind = kind;
    shadow->triangle_count = count;
    shadow->triangles = shadow_triangles;
    shadow->centers = shadow_centers;
    func_08F380(transform, (int)shadow, 0, 0, 0);
    if (func_001050(1)) {
        func_08F380(transform, (int)shadow, 0, 0, 1);
    }
}
