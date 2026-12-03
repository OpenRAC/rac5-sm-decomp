/* Initialize the registration record at startup for priority 0xFFFF. */
typedef struct {
    int a;
    int b;
    int c;
    float d;
} Rec;

extern Rec D_00343AB0;

void func_0C9D08(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize != 0) {
        D_00343AB0.a = 0;
        D_00343AB0.d = 1.0f;
        D_00343AB0.c = 0;
        D_00343AB0.b = 0;
    }
}
