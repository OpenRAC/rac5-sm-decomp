extern char D_0027EDE0[];
struct TriggerVolume;
extern int func_08C780(const struct TriggerVolume *volume, const float *point);

void _cleanup_r(void *value)
{
    func_08C780((const struct TriggerVolume *)value, (const float *)D_0027EDE0);
}
