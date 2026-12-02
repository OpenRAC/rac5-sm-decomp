/* LEVEL_08:0x1C2798 -- queues the draw callback on the first object and
 * records world-space markers 15 and 16 for each eligible object. */
typedef struct Obj Obj;

extern int D_00251E60;
extern int D_003E8928;
extern float D_003E8628[][3];

extern void func_1C2858(void *draw_context, int argument);
extern void func_0A1578(int first, int second, int third, int index);
extern void func_085008(void *object, float *vector, int marker);

void func_1C2798(Obj *object)
{
    float (*entry)[3];

    if (D_00251E60 == 0) {
        func_0A1578((int)func_1C2858, 0, D_003E8928, 0);
    } else if (D_00251E60 >= 64) {
        return;
    }

    /* Retail tests the first index only and writes the pair consecutively. */
    entry = &D_003E8628[D_00251E60];
    func_085008(object, entry[0], 15);
    D_00251E60++;
    func_085008(object, entry[1], 16);
    D_00251E60++;
}
