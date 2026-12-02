/* USA LEVEL_08.REL 0x1893A8.
 * Profile pinned linked 624/652 bytes.
 * 82 differing words, starting at +0x0.
 * Next trial. Find independent evidence for the position snapshot before trying
 * to account for its stores. Compare other sweep callers for scratch/result
 * layout and reconcile the scheduler's word-vs-pointer declarations before
 * promotion.
 */

typedef struct {
    float m[16];
} Matrix;

typedef struct {
    int type;
    float values[9];
} Shape;

typedef struct {
    unsigned char count;
    char pad1[3];
    Shape *shapes;
} Collision;

typedef struct {
    char pad0[0x10];
    Collision *collision;
    char pad14[0x20];
} Model;

typedef struct {
    char pad0[4];
    Model *models;
} Class;

typedef struct {
    Matrix transform;
    Class *class;
    unsigned char model, mode, phase;
    char pad47[0x11];
    float *extension;
    char pad5C[8];
    unsigned int flags;
    char pad68[8];
    float flight_time;
} Blade;

typedef struct O07C670 O07C670;
extern int D_00250B00;
extern int D_003E6B98;
extern Blade *D_0028496C;
extern float D_0026C140[];
extern void func_189890(void);
extern void func_0A1578(int, int, int, int);
extern void func_0845F8(O07C670 *, int);
extern void func_084758(Blade *);
extern void func_13A300(int, Matrix *, float, float, float);
extern float func_0274E8(void);
extern int func_0208C0(float *, void *, void *, void *, Shape *, int, float *, float);
extern int func_0288B8(void);
extern void func_040D98(int, int, void *, int, void *, float);
extern void func_18A400(Blade *);
extern void func_18A090(Blade *);

void func_1893A8(Blade *blade)
{
    float *extension = blade->extension;
    float length, previous, scale;

    if (D_00250B00 == 0) {
        func_0A1578((int)func_189890, 0, D_003E6B98, 0);
    }
    if (blade->phase == 0) {
        length = *extension + 0.06666667f;
        *extension = length;
        if (1.0f <= length) {
            *extension = 1.0f;
            blade->phase = 1;
        }
    } else if (blade->phase == 2) {
        previous = *extension;
        length = previous - 0.033333335f;
        *extension = length;
        if (length <= 0.0f) {
            func_0845F8((O07C670 *)blade, 1);
            return;
        }
        scale = length / previous;
        func_13A300(0, &blade->transform, scale, scale, scale);
    }

    if (blade->mode == 2) {
        float distance = func_0274E8() * 1.3333334f;
        float *position = &blade->transform.m[12];
        float *direction = &blade->transform.m[8];
        float displacement[4];
        float fraction;
        Blade *target;
        Collision *collision;

        blade->flight_time -= 1.0f;
        target = D_0028496C;
        collision = target->class->models[target->model].collision;
        if ((unsigned char)func_0208C0(&fraction, displacement, position, direction,
                                      collision->shapes, collision->count,
                                      target->transform.m, distance)) {
            func_040D98(3, 1, position, (int)direction, blade,
                        D_0026C140[func_0288B8()]);
            func_0845F8((O07C670 *)blade, 1);
            if (blade->flags & 6) {
                func_084758(blade);
            }
        } else {
            position[0] += direction[0] * distance;
            position[1] += direction[1] * distance;
            position[2] += direction[2] * distance;
            if (blade->flight_time <= 0.0f) {
                blade->phase = 2;
            }
            func_18A400(blade);
        }
    } else {
        func_18A090(blade);
    }
}
