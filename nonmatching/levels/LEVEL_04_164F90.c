/* USA LEVEL_04.REL:0x164F90, 344 bytes. Initialize the callback record
 * and four related vectors when the setup sentinel is supplied.
 * Pinned / gnu-ee-trial, -quiet -O2 -G0: 62 differing words at the
 * reference pose, first at +0x08. Reopen with the callback and vector
 * address lifetimes across both memset calls and reviewed local bindings.
 */
typedef struct {
    int index;
    int state;
    int flags;
    float scale;
} Control;

typedef struct {
    void (*reset)(char *, int);
    void (*apply)(char *, int, float *);
    void (*unused)(void);
    void (*position)(char *, float *);
    float factor;
} Callbacks;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

extern Control D_003AE0B8;
extern Callbacks D_003AE0C8;
extern Vec4 D_003AE0E0[4];
extern float D_00227428;
extern float D_002442A0[];

extern void *memset(void *, int, unsigned int);
extern void func_164C60(char *, int);
extern void func_1DD3D8(char *, int, float *);
extern void func_1650E8(char *, float *);

void func_164F90(int enabled, int selector)
{
    Vec4 *vec = D_003AE0E0;

    if (selector == 0xFFFF && enabled != 0) {
        D_003AE0B8.index = 0;
        D_003AE0B8.scale = 1.0f;
        D_003AE0B8.state = 0;
        D_003AE0B8.flags = 0;
        memset(&D_003AE0C8, 0, sizeof(D_003AE0C8));
        D_003AE0C8.reset = func_164C60;
        D_003AE0C8.apply = func_1DD3D8;
        D_003AE0C8.factor = D_00227428;
        D_003AE0C8.position = func_1650E8;
        memset(vec, 0, sizeof(D_003AE0E0));

        vec[0].x = -D_002442A0[1];
        vec[3].w = 0.7165312767028809f;
        vec[0].y = D_002442A0[0];
        vec[1].x = -D_002442A0[5];
        vec[1].y = D_002442A0[3];
        vec[2].x = -D_002442A0[2];
        vec[2].y = D_002442A0[2];
        vec[3].x = -0.01111111231148243f;
        vec[3].y = 0.01111111231148243f;
        vec[3].z = 0.3333333432674408f;
        vec[0].z = 0.3333333432674408f;
        vec[0].w = 0.7165312767028809f;
        vec[1].z = 0.3333333432674408f;
        vec[1].w = 0.7165312767028809f;
        vec[2].z = 0.3333333432674408f;
        vec[2].w = 0.7165312767028809f;
    }
}
