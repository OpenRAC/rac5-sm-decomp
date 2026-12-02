/* LEVEL_08.REL:0x01AC70 -- copies the four floats of the global record at
   0x0027EDE0 into the argument vector, field by field. */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

extern Vec4 D_0027EDE0;

void func_01AC70(float dst[4])
{
    dst[0] = D_0027EDE0.x;
    dst[1] = D_0027EDE0.y;
    dst[2] = D_0027EDE0.z;
    dst[3] = D_0027EDE0.w;
}
