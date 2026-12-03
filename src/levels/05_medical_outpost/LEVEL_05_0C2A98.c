/* Initialize the registration record at startup for priority 0xFFFF. */
typedef struct {
    int a;
    int b;
    int c;
    float d;
} Rec;

extern Rec D_00315170;

void func_0C2A98(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize != 0) {
        D_00315170.a = 0;
        D_00315170.d = 1.0f;
        D_00315170.c = 0;
        D_00315170.b = 0;
    }
}
