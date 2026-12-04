/* Initialize the registration record at startup for priority 0xFFFF. */
typedef struct {
    int a;
    int b;
    int c;
    float d;
} Rec;

extern Rec D_002FA6F0;

void func_0BB290(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize != 0) {
        D_002FA6F0.a = 0;
        D_002FA6F0.d = 1.0f;
        D_002FA6F0.c = 0;
        D_002FA6F0.b = 0;
    }
}
