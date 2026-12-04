/* Initialize the registration record at startup for priority 0xFFFF. */
typedef struct {
    int a;
    int b;
    int c;
    float d;
} Rec;

extern Rec D_310A30;

void func_0C17A0(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize != 0) {
        D_310A30.a = 0;
        D_310A30.d = 1.0f;
        D_310A30.c = 0;
        D_310A30.b = 0;
    }
}
