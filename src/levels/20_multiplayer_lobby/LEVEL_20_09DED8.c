/* Initialize the registration record at startup for priority 0xFFFF. */
typedef struct {
    int a;
    int b;
    int c;
    float d;
} Rec;

extern Rec D_0019AA30;

void func_09DED8(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize != 0) {
        D_0019AA30.a = 0;
        D_0019AA30.d = 1.0f;
        D_0019AA30.c = 0;
        D_0019AA30.b = 0;
    }
}
