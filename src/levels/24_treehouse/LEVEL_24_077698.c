typedef struct Obj Obj;
typedef struct Mat Mat;

extern float func_077590(Obj *actor, Mat *matrix, int index);
extern void func_11AEE0(Mat *dst, const Mat *transform, const Obj *actor);

float func_077698(void *actor, void *matrix, int index)
{
    float scale = func_077590(actor, matrix, index);

    func_11AEE0(matrix, matrix, actor);
    return scale;
}
