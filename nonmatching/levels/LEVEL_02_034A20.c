/* Rykan V, pinned: 884/848 bytes, first difference +0x0.
 * Recover the endpoint and edge-helper contracts before testing the interpolation branch structure.
 */

typedef struct {
    float x;
    float z;
} Point2;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Point3;

typedef struct {
    char pad00[4];
    Point3 *points;
} PointList;

typedef struct {
    Point2 current;
    Point2 origin;
    char pad10[8];
    PointList *first;
    PointList *second;
    char pad20[8];
    struct Edge *edges;
    unsigned char start;
    unsigned char end;
} Path;

typedef struct Edge {
    Point2 sides[2];
    Point2 direction;
} Edge;

extern int func_035090(char *path);
extern void func_034D70(Path *path, const Point3 *target);
extern int func_035480(Path *path, Point3 *point, unsigned char index);
extern float func_118D00(Point2 *point, Point2 *edge, Point2 *origin, Point2 *delta);

void func_034A20(Path *path, const Point3 *target, int flags)
{
    Point3 origin;
    Point2 delta;
    PointList *first;
    PointList *second;

    if ((flags & 0x10) != 0 && func_035090((char *)path)) {
        func_034D70(path, target);
        return;
    }

    origin.x = path->origin.x;
    origin.y = 0.0f;
    origin.z = path->origin.z;
    origin.w = 0.0f;
    path->current = path->origin;
    delta.x = target->x - origin.x;
    delta.z = target->z - origin.z;
    first = path->first;
    second = path->second;
    if (delta.x * delta.x + delta.z * delta.z == 0.0f)
        return;
    if (func_035480(path, &origin, path->start))
        return;

    if (path->start < path->end) {
        short i;
        for (i = path->end; path->start < i; --i) {
            Point2 point;
            Edge *edge = &path->edges[i];
            float scale;
            point.x = first->points[i].x;
            point.z = first->points[i].z;
            scale = func_118D00(&point, &edge->direction, &path->current, &delta);
            if (1.0f < scale || scale < 0.0f) {
                Point3 *limit = &(1.0f < scale ? second : first)->points[i];
                path->current.x = limit->x;
                path->current.z = limit->z;
                delta.x = target->x - path->current.x;
                delta.z = target->z - path->current.z;
            } else {
                Point3 *limit = &first->points[i];
                path->current.x = limit->x + edge->direction.x * scale;
                path->current.z = limit->z + edge->direction.z * scale;
            }
        }
    } else if (path->end < path->start) {
        unsigned char i;
        for (i = path->end; i < path->start; ++i) {
            Point2 point;
            Edge *edge = &path->edges[i + 1];
            float scale;
            point.x = first->points[i + 1].x;
            point.z = first->points[i + 1].z;
            scale = func_118D00(&point, &edge->direction, &path->current, &delta);
            if (1.0f < scale || scale < 0.0f) {
                Point3 *limit = &(1.0f < scale ? second : first)->points[i + 1];
                path->current.x = limit->x;
                path->current.z = limit->z;
                delta.x = target->x - path->current.x;
                delta.z = target->z - path->current.z;
            } else {
                Point3 *limit = &first->points[i + 1];
                path->current.x = limit->x + edge->direction.x * scale;
                path->current.z = limit->z + edge->direction.z * scale;
            }
        }
    }
}
