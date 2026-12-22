/* RAC5 role
 * Symbol: func_16FF90
 * Name: DrawClankBotPortGlow
 * Kind: descriptive
 * Subsystem: Clank bot port / Glow sprites
 * Confidence: medium
 * Behavior: Draws the glow of a clank bot port when the camera is within 15
 *   units. It builds two draw records in frame memory. The first is a fixed
 *   group of six triangles from a template, recolored when the configuration
 *   is not bright. The second is a quad turned to face the camera, whose
 *   texture coordinate can be shifted by a global option and is offset by the
 *   bright flag. Both are filed in the list of transparent batches with view
 *   255, the current view.
 * Evidence: The update slot of the class ClankBotPort calls it, and the
 *   activate slot prepares the templates D_003AB190 and D_003AB4F0.
 *   func_01AC80 copies the camera position and func_003450 returns the view
 *   record; func_0965A0 and func_0965E0 are the frame allocators and
 *   func_095A50 is the function that files a transparent batch.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x16FF90; one complete USA placement
 */

/* LEVEL_02.REL:0x16FF90 */
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Matrix {
    Vec4 side;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct Vertex {
    Vec4 coordinate_00;
    Vec4 color_10;
    Vec4 position_20;
} Vertex;

typedef struct Triangle {
    Vertex corners[3];
} Triangle;

typedef struct Centers {
    Vec4 values[6];
} Centers;

typedef struct Fan {
    Triangle triangles[6];
} Fan;

typedef struct Quad {
    Triangle triangles[2];
} Quad;

typedef struct DrawRecord {
    int word_00;
    float scale_04;
    float word_08;
    float alpha_0C;
    short count_10;
    char pad_12[2];
    int texture_14;
    void *centers_18;
    Triangle *triangles_1C;
} DrawRecord;

typedef struct TextureTable {
    char pad_00[0x68];
    int glow_68;
    char pad_6C[0xAC - 0x6C];
    int flare_AC;
} TextureTable;

typedef struct Config {
    char pad_00[8];
    unsigned char bright_08;
} Config;

typedef struct Object {
    char pad_00[0x30];
    Vec4 position_30;
    char pad_40[0x54 - 0x40];
    const Config *config_54;
} Object;

extern const Fan D_003AB190;
extern const Quad D_003AB4F0;
extern const Centers D_003AB610;
extern const Centers D_003AB630;
extern Matrix D_003AB690;
extern TextureTable D_002AF2C0;
extern const Vec4 D_0021C560;
extern const Vec4 D_0021C570;
extern const Vec4 D_0021C580;
extern const Vec4 D_0021C590;
extern const Vec4 D_0022CE08;

extern void func_01AC80(Vec4 *position);
extern unsigned int func_003450(void);
extern int func_02ABB8(unsigned int bit);
extern void *func_0965A0(unsigned int size);
extern int func_0965E0(int size);
extern void func_095A50(const Matrix *matrix, int draw, unsigned char a, unsigned char b, unsigned char view);

static inline void Subtract(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static inline float LengthSquared(const Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static inline void Copy4(Vec4 *d, const Vec4 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
    d->w = s->w;
}

static inline void Negate(Vec3 *d, const Vec3 *s)
{
    d->x = -s->x;
    d->y = -s->y;
    d->z = -s->z;
}

static inline void SetDarkColors(Triangle *triangles)
{
    unsigned int i;
    unsigned int j;

    for (i = 0; i < 6; i++) {
        for (j = 0; j < 3; j++) {
            if (j == 0 && i < 3)
                triangles[i].corners[j].color_10 = D_0021C590;
            else
                triangles[i].corners[j].color_10 = D_0021C580;
        }
    }
}

static inline void FlipCoordinates(Triangle *triangles)
{
    unsigned int i;
    unsigned int j;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 3; j++)
            triangles[i].corners[j].coordinate_00.x = triangles[i].corners[j].coordinate_00.x == 0.0f ? 0.1f : 0.0f;
    }
}

static inline void SetFlareColors(Triangle *triangles, const Config *config)
{
    const Vec4 *color;
    unsigned int i;
    unsigned int j;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 3; j++) {
            color = config->bright_08 ? &D_0021C560 : &D_0021C570;
            triangles[i].corners[j].color_10 = *color;
            triangles[i].corners[j].coordinate_00.x += config->bright_08 * 0.1f;
        }
    }
}

void func_16FF90(Object *object)
{
    const Config *config;
    Vec4 camera;
    Vec3 offset;
    Matrix matrix;
    DrawRecord *draw;
    Centers *centers;
    Triangle *triangles;
    const Matrix *view;

    func_01AC80(&camera);
    config = object->config_54;
    Subtract(&offset, (const Vec3 *)&camera, (const Vec3 *)&object->position_30);
    if (LengthSquared(&offset) <= 225.0f) {
        draw = func_0965A0(sizeof(DrawRecord));
        centers = func_0965A0(sizeof(Centers));
        triangles = (Triangle *)func_0965E0(sizeof(Fan));
        if (draw != 0 && centers != 0 && triangles != 0) {
            *(Fan *)triangles = D_003AB190;
            *centers = D_003AB630;
            draw->texture_14 = D_002AF2C0.glow_68;
            draw->alpha_0C = 1.0f;
            draw->scale_04 = 1.4f;
            draw->count_10 = 6;
            draw->word_00 = 0;
            draw->word_08 = 0.0f;
            draw->centers_18 = centers;
            draw->triangles_1C = triangles;
            if (config->bright_08 == 0)
                SetDarkColors(triangles);
            Copy4(&D_003AB690.position, &object->position_30);
            func_095A50(&D_003AB690, (int)draw, 0, 0, 0xFF);

            draw = func_0965A0(sizeof(DrawRecord));
            centers = func_0965A0(0x20);
            triangles = (Triangle *)func_0965E0(sizeof(Quad));
            *(Quad *)triangles = D_003AB4F0;
            *centers = D_003AB610;
            draw->texture_14 = D_002AF2C0.flare_AC;
            if (func_02ABB8(4))
                FlipCoordinates(triangles);
            SetFlareColors(triangles, config);
            draw->triangles_1C = triangles;
            draw->centers_18 = centers;
            draw->word_00 = 0;
            draw->word_08 = 0.0f;
            draw->alpha_0C = 1.0f;
            draw->scale_04 = 1.6f;
            draw->count_10 = 2;
            view = (const Matrix *)func_003450();
            Copy4(&matrix.position, &D_003AB690.position);
            Copy4(&matrix.forward, &view->forward);
            Copy4(&matrix.up, &D_0022CE08);
            Negate((Vec3 *)&matrix.side, (const Vec3 *)&view->side);
            matrix.side.w = 0.0f;
            func_095A50(&matrix, (int)draw, 0, 0, 0xFF);
        }
    }
}
