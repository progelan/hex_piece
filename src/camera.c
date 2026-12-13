#include "camera.h"
#include "config.h"
#include "util.h"

#include <math.h>

Camera3D OrbitCamera(Vector3 target, const Orbit *o)
{
    Camera3D cam = {0};

    /* Смещение и up поворачиваются одним кватернионом, поэтому up всегда
       перпендикулярен направлению взгляда — вырождения не бывает */
    cam.position   = Vector3Add(target,
                                Vector3RotateByQuaternion((Vector3){ 0, 0, o->dist }, o->rot));
    cam.target     = target;
    cam.up         = Vector3RotateByQuaternion((Vector3){ 0, 1, 0 }, o->rot);
    cam.fovy       = CAM_FOVY;
    cam.projection = CAMERA_PERSPECTIVE;

    return cam;
}

Orbit OrbitHome(void)
{
    Quaternion qx = QuaternionFromAxisAngle((Vector3){ 1, 0, 0 },
                                            -CAM_HOME_PITCH * DEG2RAD);
    Quaternion qy = QuaternionFromAxisAngle((Vector3){ 0, 1, 0 },
                                            CAM_HOME_YAW * DEG2RAD);

    Orbit o;
    o.rot  = QuaternionNormalize(QuaternionMultiply(qy, qx));
    o.dist = CAM_HOME_DIST;
    return o;
}

/* Поворот в системе камеры (справа от текущей ориентации) */
static void OrbitTurnLocal(Orbit *o, Vector3 axis, float angle)
{
    if (angle == 0.0f) return;

    Quaternion dq = QuaternionFromAxisAngle(axis, angle);
    o->rot = QuaternionNormalize(QuaternionMultiply(o->rot, dq));
}

void OrbitTurnWorld(Orbit *o, Vector3 axis, float angle)
{
    if (angle == 0.0f) return;

    Quaternion dq = QuaternionFromAxisAngle(axis, angle);
    o->rot = QuaternionNormalize(QuaternionMultiply(dq, o->rot));
}

/* Горизонтальная ось «вправо» камеры — по ней делается наклон */
static Vector3 OrbitRightAxis(const Orbit *o)
{
    Vector3 right = Vector3RotateByQuaternion((Vector3){ 1, 0, 0 }, o->rot);
    Vector3 horiz = { right.x, 0.0f, right.z };
    float len = Vector3Length(horiz);

    if (len < 1e-3f) return (Vector3){ 1, 0, 0 };
    return Vector3Scale(horiz, 1.0f / len);
}

/* Текущий наклон к горизонту, радианы */
static float OrbitPitch(const Orbit *o)
{
    Vector3 dir = Vector3RotateByQuaternion((Vector3){ 0, 0, 1 }, o->rot);
    return asinf(ClampF(dir.y, -1.0f, 1.0f));
}

void OrbitTilt(Orbit *o, float delta)
{
    float cur  = OrbitPitch(o);
    float want = ClampF(cur + delta,
                        CAM_KEY_PITCH_MIN * DEG2RAD,
                        CAM_KEY_PITCH_MAX * DEG2RAD);

    /* Положительный угол опускает камеру */
    OrbitTurnWorld(o, OrbitRightAxis(o), -(want - cur));
}

/* Точка на виртуальной сфере arcball: центр экрана — полюс,
   экранные X/Y — соответствующие оси. За краем сферы —
   гиперболическая зона, чтобы вращение не «залипало». */
static Vector3 ArcballVec(Vector2 sp, float radius)
{
    float px = (sp.x - 0.5f * (float)GetScreenWidth())  / radius;
    float py = (0.5f * (float)GetScreenHeight() - sp.y) / radius;
    float d2 = px * px + py * py;
    float z;

    if (d2 <= 0.5f)       z = sqrtf(1.0f - d2);
    else if (d2 <= 1.0f)  z = 0.5f / sqrtf(d2);
    else {
        float k = 1.0f / sqrtf(d2);
        px *= k;
        py *= k;
        z = 0.5f;
    }

    return Vector3Normalize((Vector3){ px, py, z });
}

void OrbitDrag(Orbit *o, Vector2 prev, Vector2 cur)
{
    float radius = CAM_ARC_SPHERE * fminf((float)GetScreenWidth(),
                                          (float)GetScreenHeight());

    Vector3 a = ArcballVec(prev, radius);
    Vector3 b = ArcballVec(cur,  radius);

    /* Ось — векторное произведение; такой знак заставляет поле
       следовать за курсором */
    Vector3 axis = Vector3CrossProduct(b, a);
    float len = Vector3Length(axis);
    if (len < 1e-8f) return;

    float angle = atan2f(len, Vector3DotProduct(a, b));
    OrbitTurnLocal(o, Vector3Scale(axis, 1.0f / len), angle);
}

void OrbitZoom(Orbit *o, float wheel)
{
    if (wheel == 0.0f) return;
    o->dist = ClampF(o->dist - wheel * CAM_ZOOM_STEP, CAM_DIST_MIN, CAM_DIST_MAX);
}
