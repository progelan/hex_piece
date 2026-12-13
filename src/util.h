/* util.h — мелочи, которым не место в отдельных модулях */
#ifndef UTIL_H
#define UTIL_H

static inline float ClampF(float v, float lo, float hi)
{
    return v < lo ? lo : (v > hi ? hi : v);
}

#endif /* UTIL_H */
