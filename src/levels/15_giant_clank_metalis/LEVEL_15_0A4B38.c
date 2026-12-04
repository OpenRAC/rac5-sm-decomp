/* Initialize the registration record at startup for priority 0xFFFF. */
typedef struct {
    int a;
    int b;
    int c;
    float d;
} Rec;

extern Rec D_240AF0;

void func_0A4B38(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize != 0) {
        D_240AF0.a = 0;
        D_240AF0.d = 1.0f;
        D_240AF0.c = 0;
        D_240AF0.b = 0;
    }
}
