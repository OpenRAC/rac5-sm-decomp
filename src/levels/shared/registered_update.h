/* Register the local callback and forward the incoming update step. */
typedef void (*UpdateCallback)(void *object);

extern int REGISTER_UPDATE_CALLBACK(void *object, UpdateCallback callback, unsigned int key);
extern void LEVEL_UPDATE_CALLBACK(void *object);
extern void UPDATE_OBJECT(void *object, float step);

static __inline__ void register_update(void *object, float step)
{
    REGISTER_UPDATE_CALLBACK(object, LEVEL_UPDATE_CALLBACK, 1);
    UPDATE_OBJECT(object, step);
}
