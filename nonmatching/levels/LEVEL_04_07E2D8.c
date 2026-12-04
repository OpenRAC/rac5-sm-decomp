/* USA LEVEL_04.REL:07E2D8. Builds a viewer-facing frame and submits four effect layers.
 * Measured with gnu-ee-trial-divpad and gnu-ee-trial.
 * LEVEL_04.REL:07E2D8: 820/944 linked bytes,
 * 231 differing words, first difference +0x0.
 * LEVEL_06.REL:074A58: 820/944 linked bytes,
 * 232 differing words, first difference +0x0.
 * LEVEL_08.REL:082E58: 820/944 linked bytes,
 * 232 differing words, first difference +0x0.
 * Reopen when the following can be tested. Recover the producer's packed
 * frame declaration and the lifetime of the request fields around the three
 * transform calls.
 */

typedef struct {
    float v[3];
} Vec3;

typedef struct {
    float axis[3][4];
    float pos[4];
} Frame;

typedef struct {
    Vec3 x, y, z, pos;
} PackedFrame;

typedef struct {
    unsigned int color;
    char pad04[0x0c];
    void *resource;
    float extra[2];
} Layer;

typedef struct {
    char pad00[0x18];
    float scale;
    Layer layer[4];
} Settings;

typedef struct {
    Settings *settings;
    void *first;
    int second;
} Context;

typedef struct {
    float amplitude;
    float field04;
    float extents[4][2];
} Input;

typedef struct {
    unsigned int flags;
    PackedFrame *frame;
    float extent[2];
    float extra[2];
    unsigned int color;
} Request;

extern char *func_000FD0(void);
extern float sqrtf(float);
extern void func_133318(float *, float *, float *, float *, float *);
extern void func_1353A0(float scale, PackedFrame *out, const PackedFrame *in,
                       const Vec3 *origin, const float *axis);
extern int func_09BA78(void *, int, void *, unsigned int, unsigned int,
                       const Request *, unsigned int);
extern unsigned int D_0020F934;
extern int D_002B6E28[], D_002B6E30[], D_002B6E38[];

void func_07E2D8(const Input *input, const Context *ctx, const Frame *basis,
                 const Vec3 *offset, const Vec3 *scale, unsigned int alpha)
{
    const Settings *settings = ctx->settings;
    Frame *view = (Frame *)func_000FD0();
    Vec3 p, z;
    PackedFrame frame;
    Request request;
    float length, factor;
    unsigned int i;

    p.v[0] = basis->pos[0] + offset->v[0];
    p.v[1] = basis->pos[1] + offset->v[1];
    p.v[2] = basis->pos[2] + offset->v[2];
    z.v[0] = p.v[0] - view->pos[0];
    z.v[1] = p.v[1] - view->pos[1];
    z.v[2] = p.v[2] - view->pos[2];
    length = z.v[0] * z.v[0] + z.v[1] * z.v[1] + z.v[2] * z.v[2];
    if (length < 2.384185791015625e-7f) {
        z.v[0] = view->axis[2][0];
        z.v[1] = view->axis[2][1];
        z.v[2] = view->axis[2][2];
    } else {
        float inv = 1.0f / sqrtf(length);
        z.v[0] *= inv;
        z.v[1] *= inv;
        z.v[2] *= inv;
    }
    z.v[0] = -z.v[0];
    z.v[1] = -z.v[1];
    z.v[2] = -z.v[2];
    func_133318(frame.x.v, frame.y.v, z.v, view->axis[1], view->axis[0]);

    frame.z.v[0] = z.v[0];
    frame.z.v[1] = z.v[1];
    frame.z.v[2] = z.v[2];
    frame.pos.v[0] = 0.0f;
    frame.pos.v[1] = 0.0f;
    frame.pos.v[2] = 0.0f;
    factor = settings->scale * input->amplitude + 1.0f;
    func_1353A0(scale->v[0] * factor, &frame, &frame, 0, basis->axis[0]);
    func_1353A0(scale->v[1] * factor, &frame, &frame, 0, basis->axis[1]);
    func_1353A0(scale->v[2] * factor, &frame, &frame, 0, basis->axis[2]);
    frame.pos = p;

    for (i = 0; i < 4; ++i) {
        const Layer *layer = &settings->layer[i];
        request.flags = 15;
        request.frame = &frame;
        request.extent[0] = input->extents[i][0];
        request.extent[1] = input->extents[i][1];
        request.extra[0] = layer->extra[0];
        request.extra[1] = layer->extra[1];
        request.color = (layer->color & 0x00ffffffu) | (alpha << 24);
        if (D_0020F934 & 1) {
            D_002B6E28[0] = 0;
            D_002B6E30[0] = 0;
            D_002B6E38[0] = -1;
            func_09BA78(ctx->first, ctx->second, layer->resource, 0, 0, &request, 0);
        }
    }
}
