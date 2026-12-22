/* RAC5 role
 * Symbol: func_18D700
 * Name: DrawQuadLayers
 * Kind: descriptive
 * Subsystem: Effects / Layered quads
 * Confidence: high
 * Behavior: Draws a list of textured quads that share one position and one
 *   base orientation. For each layer it scales the texture offset and size by
 *   the given factors, turns the two quad axes by the layer angles, scales
 *   them by the layer size and the given length, and submits the quad with the
 *   material selected by the layer index and with the layer color for each
 *   enabled view.
 * Evidence: func_12C3D0 rotates two axes by two angles, func_12BFD8 scales
 *   the frame and func_09A950 queues a primitive; the counters per view at
 *   D_002B1F28, D_002B1F30 and D_002B1F38 are reset first. The owner of the
 *   layer list is not known.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x18D700; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x18D700 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float u, v;
} Uv;

typedef struct {
    Vec3 right;
    Vec3 up;
    Vec3 forward;
} Basis;

typedef struct {
    Vec3 right;
    Vec3 up;
    Vec3 forward;
    Vec3 pos;
} Frame;

typedef struct {
    int kind;
    Frame *frame;
    Uv offset;
    Uv scale;
    unsigned int color;
} Quad;

typedef struct {
    int texture_00;
    int flags_04;
    int unk_08;
} Material;

typedef struct {
    int unk_00;
    int state_04;
    float scale_u_08;
    float scale_v_0C;
    float offset_u_10;
    float offset_v_14;
    int material_18;
    float size_1C;
    int unk_20;
    unsigned int color_24;
    float turn_28;
    float tilt_2C;
} Layer;

extern unsigned int D_0020A774;
extern int D_002B1F28[];
extern int D_002B1F30[];
extern int D_002B1F38[];

extern void func_12C3D0(Vec3 *right, Vec3 *up, const Vec3 *base_right, const Vec3 *base_up, float turn, float tilt);
extern void func_12BFD8(int flag, Frame *frame, float x, float y, float z);
extern int func_09A950(int texture, int flags, int state, int d, int e, Quad *quad, unsigned int view);

static __inline__ void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void Submit(int texture, int flags, int state, Quad *quad)
{
    unsigned int view;

    for (view = 0; view < 1; view++) {
        if (D_0020A774 & (1 << view)) {
            D_002B1F28[view] = 0;
            D_002B1F30[view] = 0;
            D_002B1F38[view] = -1;
            func_09A950(texture, flags, state, 0, 0, quad, view);
        }
    }
}

static __inline__ void DrawQuad(Material *materials, int index, int state, Frame *frame, const Uv *offset, const Uv *scale, unsigned int color)
{
    Quad quad;

    quad.kind = 0xF;
    quad.frame = frame;
    quad.offset = *offset;
    quad.scale = *scale;
    quad.color = color;
    Submit(materials[index].texture_00, materials[index].flags_04, state, &quad);
}

static __inline__ void Orient(Frame *frame, const Basis *basis, float turn, float tilt)
{
    func_12C3D0(&frame->right, &frame->up, &basis->right, &basis->up, turn, tilt);
    Copy(&frame->forward, &basis->forward);
}

void func_18D700(Material *materials, Layer *layer, int count, const Basis *basis, const Vec3 *pos, float size, float length, float u, float v)
{
    Frame frame;
    Uv offset;
    Uv scale;
    Layer *end = layer + count;
    float width;

    frame.pos = *pos;
    for (; layer != end; layer++) {
        width = layer->size_1C * size;
        offset.u = u * layer->offset_u_10;
        offset.v = v * layer->offset_v_14;
        scale.u = layer->scale_u_08;
        scale.v = layer->scale_v_0C * length;
        Orient(&frame, basis, layer->turn_28, layer->tilt_2C);
        func_12BFD8(0, &frame, width, width, length);
        DrawQuad(materials, layer->material_18, layer->state_04, &frame, &offset, &scale, layer->color_24);
    }
}
