/* RAC5 role
 * Symbol: func_1605B8
 * Name: DrawObjectMarkers
 * Kind: descriptive
 * Subsystem: Effects / Object markers
 * Confidence: medium
 * Behavior: Draws one textured screen sprite above every object of a list
 *   while the enable byte is set and packet space is left. The sprite sits a
 *   little above the object, is pulled half a unit toward the camera, pulses
 *   in size with the pair that LEVEL_03:0x17A3E8 rotates, is green when the
 *   object state byte is set and red otherwise, and fades with its width on
 *   the screen. The written vertices are then added to the current packet or
 *   start a new one.
 * Evidence: LEVEL_03:0x17A3E8 rotates the 16-byte points of the same list
 *   and reads the same enable byte D_001C54B4. func_0922A8 gives the texture
 *   size, func_092280 the view used by the sprite projection, and the start
 *   and end follow the accepted packet helpers LEVEL_03:0x104298 and
 *   LEVEL_03:0x104330. What the objects are is not known.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x1605B8; 7 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x1605B8 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad_00[8];
    float x;
    float y;
} Pulse;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
    char pad_40[5];
    unsigned char state;
    char pad_46[0x12];
    Pulse *pulse;
    char pad_5C[0x24];
} Object;

typedef struct {
    char pad_00[0xC];
    Object *objects;
    char pad_10[0x20];
    int count;
} List;

typedef struct {
    float matrix[4][4];
    char pad_40[0x80];
    Vec3 center;
    float limit_x;
    float limit_y;
    float scale_x;
    float scale_y;
} View;

typedef struct {
    char pad_00[0x30];
    Vec3 position;
} Camera;

typedef struct {
    float u, v, q, pad_0C;
    float red, green, blue, alpha;
    float x, y, z, w;
} Vertex;

typedef struct {
    Vertex corner[2];
} Sprite;

typedef struct {
    char pad_00[0xA];
    unsigned short count;
} Packet;

typedef struct {
    char pad_00[0x1C];
    unsigned int marker;
} Textures;

extern unsigned char D_001C54B4;
extern int D_001C70F4;
extern int D_001E16F8[];
extern Textures D_00263C80;
extern int D_002684C8[];
extern int D_002684D0[];
extern Packet *D_002684D8[];
extern unsigned int D_002684E8[];
extern int D_002684F0[];
extern int D_002684F8[];

extern float fabsf(float x);
extern float sqrtf(float x);
extern Camera *func_000FD0(void);
extern int func_027930(unsigned int bit);
extern int func_0918C8(int vertices, int count, unsigned int state, int kind, int e, int mesh, unsigned int view);
extern View *func_092280(unsigned int slot, int alternate);
extern void func_0922A8(int *width, int *height, unsigned int texture);

#define SET_POSITION(vertex, left, top, depth) \
    (vertex)->x = (left); \
    (vertex)->y = (top); \
    (vertex)->z = (depth); \
    (vertex)->w = 1.0f

#define SET_COLOR(vertex, color) \
    (vertex)->red = ((color) & 0xFF) * 0.5f; \
    (vertex)->green = (((color) & 0xFF00) >> 8) * 0.5f; \
    (vertex)->blue = (((color) & 0xFF0000) >> 16) * 0.5f; \
    (vertex)->alpha = (((color) & 0xFF000000) >> 24) * 0.5f

/* The far corner of the texture is its packed size. */
#define SET_TEXTURE_CORNER(vertex, size) \
    do { /* FAKEMATCH: the do { } while (0) of this macro, which is used once, only steers the compiler; without it 9 of 627 words differ */ \
        (vertex)->u = (size) & 0xFFFF; \
        (vertex)->v = ((size) >> 16) & 0xFFFF; \
    } while (0)

/* The first corner starts the sprite, the second one closes it. */
#define WRITE_FIRST_CORNER(vertex, left, top, depth, color) \
    do { /* FAKEMATCH: the do { } while (0) of this macro, which is used once, only steers the compiler; without it the code is 8 bytes shorter */ \
        (vertex)->u = 0.0f; \
        (vertex)->v = 0.0f; \
        SET_POSITION(vertex, left, top, depth); \
        SET_COLOR(vertex, color); \
    } while (0)

#define FINISH_CORNER(vertex, right, bottom, depth, color) \
    do { /* FAKEMATCH: the do { } while (0) of this macro, which is used once, only steers the compiler; without it 15 of 627 words differ */ \
        (vertex)->q = 1.0f; \
        SET_COLOR(vertex, color); \
        SET_POSITION(vertex, right, bottom, depth); \
    } while (0)

#define WRITE_SECOND_CORNER(vertex, size, right, bottom, depth, color) \
    do { /* FAKEMATCH: the do { } while (0) of this macro, which is used once, only steers the compiler; without it 24 of 627 words differ */ \
        SET_TEXTURE_CORNER(vertex, size); \
        FINISH_CORNER(vertex, right, bottom, depth, color); \
    } while (0)

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ int BeginVertices(void)
{
    unsigned int i;

    for (i = 0; i < 1; i++) {
        int bit = D_001C70F4 & (1 << i);

        if (bit) {
            int start = D_002684C8[i];
            int aligned = (start + 3) & -4;

            D_002684C8[i] = aligned;
            D_002684D0[i] -= aligned - start;
        }
    }
    return D_002684C8[0];
}

static __inline__ int Weighted(int amount, unsigned int key)
{
    return amount * D_001E16F8[(key >> 2) & 15];
}

static __inline__ void Submit(int count, int size, unsigned int texture, int kind)
{
    int amount = count * size;
    unsigned int key;
    unsigned int i;

    if (amount == 0)
        return;
    key = (texture << 16) | 0x80001044;
    for (i = 0; i < 1; i++) {
        int bit = 1 << i;

        if (D_001C70F4 & bit) {
            int bytes;

            if (key == D_002684E8[i] && D_002684F0[i] == 0 && kind == D_002684F8[i]) {
                D_002684D8[i]->count += amount;
            } else if (func_0918C8(D_002684C8[i], amount, key, kind, 0, 0, i) == 0) {
                return;
            }
            bytes = Weighted(amount, key);
            D_002684E8[i] = key;
            D_002684F0[i] = 0;
            D_002684F8[i] = kind;
            D_002684C8[i] += bytes;
            D_002684D0[i] -= bytes;
        }
    }
}

static __inline__ int MinInt(int a, int b)
{
    return a < b ? a : b;
}

void func_1605B8(List *list)
{
    int width;
    int height;
    int total = list->count;

    if (total != 0 && D_001C54B4 != 0) {
        Vertex *start = (Vertex *)BeginVertices();
        Vertex *out = start;
        Vertex *limit = start + (unsigned int)D_002684D0[0] / sizeof(Sprite) * 2;
        unsigned int texture = D_00263C80.marker;
        unsigned int size;
        Camera *camera;

        func_0922A8(&width, &height, texture);
        size = width | (height << 16);
        camera = func_000FD0();
        {
            float eye_x = camera->position.x;
            float eye_y = camera->position.y;
            float eye_z = camera->position.z;
            const View *view = func_092280(0, 0);
            float center_x = view->center.x;
            float center_y = view->center.y;
            float center_z = view->center.z;
            float limit_x = view->limit_x;
            float limit_y = view->limit_y;
            float scale_x = view->scale_x;
            float scale_y = view->scale_y;
            float m00 = view->matrix[0][0];
            float m01 = view->matrix[0][1];
            float m02 = view->matrix[0][2];
            float m03 = view->matrix[0][3];
            float m10 = view->matrix[1][0];
            float m11 = view->matrix[1][1];
            float m12 = view->matrix[1][2];
            float m13 = view->matrix[1][3];
            float m20 = view->matrix[2][0];
            float m21 = view->matrix[2][1];
            float m22 = view->matrix[2][2];
            float m23 = view->matrix[2][3];
            float m30 = view->matrix[3][0];
            float m31 = view->matrix[3][1];
            float m32 = view->matrix[3][2];
            float m33 = view->matrix[3][3];
            Object *object = list->objects;
            Object *end = object + total;
            Pulse *pulse = object->pulse;

            do {
                float x;
                float y;
                float z;
                float dx;
                float dy;
                float dz;
                float squared;
                float radius;
                int left;
                int top;
                int right;
                int bottom;
                int depth;
                int alpha;
                unsigned int color;
                Vertex *corner;

                if (out == limit)
                    break;
                x = object->up.x * 0.912f + object->forward.x * 0.538f + object->position.x;
                y = object->up.y * 0.912f + object->forward.y * 0.538f + object->position.y;
                z = object->up.z * 0.912f + object->forward.z * 0.538f + object->position.z;
                dx = x - eye_x;
                dy = y - eye_y;
                dz = z - eye_z;
                squared = dx * dx + dy * dy + dz * dz;
                if (squared > 2.384185791015625e-07f) {
                    float scale = 1.0f / Sqrt(squared) * -0.5f;

                    x += scale * dx;
                    y += scale * dy;
                    z += scale * dz;
                }
                radius = pulse->x + 1.0f;
                /* projects the sprite and leaves when it is in front of the near plane or outside the screen */
                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 40 bytes shorter */
                    float px = x * m00 + y * m10 + z * m20 + m30;
                    float py = x * m01 + y * m11 + z * m21 + m31;
                    float pz = x * m02 + y * m12 + z * m22 + m32;
                    float pw = x * m03 + y * m13 + z * m23 + m33;
                    float inverse;
                    float sprite_size;
                    float ox;
                    float oy;
                    float oz;
                    float half_width;
                    float half_height;
                    float screen_x;
                    float screen_y;
                    float over_x;
                    float over_y;

                    if (pw < radius)
                        goto next;
                    inverse = 1.0f / pw;
                    sprite_size = radius * inverse;
                    ox = px * inverse;
                    oy = py * inverse;
                    oz = pz * inverse;
                    half_width = scale_x * sprite_size;
                    half_height = scale_y * sprite_size;
                    screen_x = center_x + ox;
                    screen_y = center_y + oy;
                    left = (int)(screen_x - half_width);
                    top = (int)(screen_y - half_height);
                    right = (int)(screen_x + half_width);
                    bottom = (int)(screen_y + half_height);
                    depth = (int)(center_z + oz);
                    over_x = fabsf(ox) - half_width;
                    over_y = fabsf(oy) - half_height;
                    if (over_x > limit_x)
                        goto next;
                    if (over_y > limit_y)
                        goto next;
                } while (0);
                alpha = ((func_027930(4) ? left - right : right - left) << 5) - 0x100;
                if (alpha <= 0)
                    goto next;
                alpha = MinInt(alpha, 0xFF);
                color = object->state ? 0xFF00 : 0xFF;
                color |= alpha << 24;
                depth = MinInt(depth + 100, 0xFFFFFF);
                WRITE_FIRST_CORNER(out, left, top, depth, color);
                corner = out + 1;
                WRITE_SECOND_CORNER(corner, size, right, bottom, depth, color);
                out += 2;
            next:
                object++;
                pulse++;
            } while (object != end);
            Submit(out - start, 1, texture, 0);
        }
    }
}
