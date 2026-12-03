/* Initialize the registration record at startup for priority 0xFFFF. */
typedef struct {
    int a;
    int b;
    int c;
    float d;
} Rec;

extern Rec D_003326B0;

void func_0C5840(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize != 0) {
        D_003326B0.a = 0;
        D_003326B0.d = 1.0f;
        D_003326B0.c = 0;
        D_003326B0.b = 0;
    }
}
