/* Initialize the registration record at startup for priority 0xFFFF. */
typedef struct {
    int a;
    int b;
    int c;
    float d;
} Rec;

extern Rec D_277570;

void func_0B2980(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize != 0) {
        D_277570.a = 0;
        D_277570.d = 1.0f;
        D_277570.c = 0;
        D_277570.b = 0;
    }
}
