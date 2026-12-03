/* Initialize the registration record at startup for priority 0xFFFF. */
typedef struct {
    int a;
    int b;
    int c;
    float d;
} Rec;

extern Rec D_00344130;

void func_0C42D8(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize != 0) {
        D_00344130.a = 0;
        D_00344130.d = 1.0f;
        D_00344130.c = 0;
        D_00344130.b = 0;
    }
}
