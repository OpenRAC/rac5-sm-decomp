extern char D_0021B860[];
struct TriggerVolume;
extern int func_082088(const struct TriggerVolume *volume, const float *point);

void _cleanup_r(void *value)
{
    func_082088((const struct TriggerVolume *)value, (const float *)D_0021B860);
}
