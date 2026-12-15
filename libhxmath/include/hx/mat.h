#ifndef HX_MAT_H
#define HX_MAT_H

#include <hx/types.h>
#include <hx/fix16.h>
#include <hx/trig.h>

/** @file
 * Matrices. A function with one matrix to read may write its result over it, whole. hx_mat_mul
 * may not.
 *
 * The checked form (<hx/check.h>) checks every pointer a function here is given for a null
 * pointer, and the limits <hx/math.h> lists. The plain form checks nothing. */

#ifdef __cplusplus
extern "C" {
#endif

void hx_mat_identity(hx_mat_t *result);

/** A rotation of zeros, no translation */
void hx_mat_zero(hx_mat_t *result);

/** a by b: b is applied to the point first. Each word of the rotation and each coordinate of the
 * translation is its products summed whole, then rounded down once. The result is neither a nor
 * b: the checked form checks it */
void hx_mat_mul(const hx_mat_t *a, const hx_mat_t *b, hx_mat_t *result);
/** hx_mat_mul with each sum rounded to the nearest, a half going up. The result is neither a nor
 * b: the checked form checks it */
void hx_mat_mul_round(const hx_mat_t *a, const hx_mat_t *b, hx_mat_t *result);

/** The rotation transposed, no translation */
void hx_mat_transpose(const hx_mat_t *m, hx_mat_t *result);

/** The inverse of a rotation with a translation. Not for a matrix that scales. Each coordinate of
 * the translation is three products summed and negated whole, then rounded down once */
void hx_mat_invert_rigid(const hx_mat_t *m, hx_mat_t *result);

/** m by a turn about an axis, the turn given as its sine and cosine: the turn is applied to the
 * point first. Each word the turn changes is two products, summed or taken apart whole, then
 * rounded down once. The pair is used as it is: one whose squares do not sum to 1 also scales
 * what it turns */
void hx_mat_rotate_x_sincos(const hx_mat_t *m, const hx_sincos_t *turn, hx_mat_t *result);
/** @copydoc hx_mat_rotate_x_sincos */
void hx_mat_rotate_y_sincos(const hx_mat_t *m, const hx_sincos_t *turn, hx_mat_t *result);
/** @copydoc hx_mat_rotate_x_sincos */
void hx_mat_rotate_z_sincos(const hx_mat_t *m, const hx_sincos_t *turn, hx_mat_t *result);

/** m by a turn about an axis: the turn is applied to the point first. The turn is by hx_sin and
 * hx_cos of the angle. Each word the turn changes is two products, summed or taken apart whole,
 * then rounded down once */
HX_PRIV_MATH_INLINE void
hx_mat_rotate_x(const hx_mat_t *m, hx_angle_t angle, hx_mat_t *result)
{
        const hx_sincos_t turn = { hx_sin(angle), hx_cos(angle) };

        HX_PRIV_MATH_POINTER(hx_mat_rotate_x, m);
        HX_PRIV_MATH_POINTER(hx_mat_rotate_x, result);

        hx_mat_rotate_x_sincos(m, &turn, result);
}

/** @copydoc hx_mat_rotate_x */
HX_PRIV_MATH_INLINE void
hx_mat_rotate_y(const hx_mat_t *m, hx_angle_t angle, hx_mat_t *result)
{
        const hx_sincos_t turn = { hx_sin(angle), hx_cos(angle) };

        HX_PRIV_MATH_POINTER(hx_mat_rotate_y, m);
        HX_PRIV_MATH_POINTER(hx_mat_rotate_y, result);

        hx_mat_rotate_y_sincos(m, &turn, result);
}

/** @copydoc hx_mat_rotate_x */
HX_PRIV_MATH_INLINE void
hx_mat_rotate_z(const hx_mat_t *m, hx_angle_t angle, hx_mat_t *result)
{
        const hx_sincos_t turn = { hx_sin(angle), hx_cos(angle) };

        HX_PRIV_MATH_POINTER(hx_mat_rotate_z, m);
        HX_PRIV_MATH_POINTER(hx_mat_rotate_z, result);

        hx_mat_rotate_z_sincos(m, &turn, result);
}

/** The same by hx_sin_fast and hx_cos_fast: the turn is that of the angle's top 12 bits */
HX_PRIV_MATH_INLINE void
hx_mat_rotate_x_fast(const hx_mat_t *m, hx_angle_t angle, hx_mat_t *result)
{
        HX_PRIV_MATH_POINTER(hx_mat_rotate_x_fast, m);
        HX_PRIV_MATH_POINTER(hx_mat_rotate_x_fast, result);

        hx_mat_rotate_x_sincos(m, &hx_priv_sincos[(uint16_t)angle >> 4], result);
}

/** @copydoc hx_mat_rotate_x_fast */
HX_PRIV_MATH_INLINE void
hx_mat_rotate_y_fast(const hx_mat_t *m, hx_angle_t angle, hx_mat_t *result)
{
        HX_PRIV_MATH_POINTER(hx_mat_rotate_y_fast, m);
        HX_PRIV_MATH_POINTER(hx_mat_rotate_y_fast, result);

        hx_mat_rotate_y_sincos(m, &hx_priv_sincos[(uint16_t)angle >> 4], result);
}

/** @copydoc hx_mat_rotate_x_fast */
HX_PRIV_MATH_INLINE void
hx_mat_rotate_z_fast(const hx_mat_t *m, hx_angle_t angle, hx_mat_t *result)
{
        HX_PRIV_MATH_POINTER(hx_mat_rotate_z_fast, m);
        HX_PRIV_MATH_POINTER(hx_mat_rotate_z_fast, result);

        hx_mat_rotate_z_sincos(m, &hx_priv_sincos[(uint16_t)angle >> 4], result);
}

/** A turn about an axis, no translation, by hx_sin and hx_cos of the angle */
void hx_mat_rotation_x(hx_angle_t angle, hx_mat_t *result);
/** @copydoc hx_mat_rotation_x */
void hx_mat_rotation_y(hx_angle_t angle, hx_mat_t *result);
/** @copydoc hx_mat_rotation_x */
void hx_mat_rotation_z(hx_angle_t angle, hx_mat_t *result);

/** The same by hx_sin_fast and hx_cos_fast */
void hx_mat_rotation_x_fast(hx_angle_t angle, hx_mat_t *result);
/** @copydoc hx_mat_rotation_x_fast */
void hx_mat_rotation_y_fast(hx_angle_t angle, hx_mat_t *result);
/** @copydoc hx_mat_rotation_x_fast */
void hx_mat_rotation_z_fast(hx_angle_t angle, hx_mat_t *result);

/** Three turns in one: hx_mat_rotation_y of y, then hx_mat_rotate_x by x, then hx_mat_rotate_z
 * by z, to the same words. The turn about z is applied to the point first and the one about y
 * last: y is a heading, x a pitch, z a bank. The angles come in the name's order */
void hx_mat_rotation_yxz(hx_angle_t y, hx_angle_t x, hx_angle_t z, hx_mat_t *result);

/** The same by hx_sin_fast and hx_cos_fast */
void hx_mat_rotation_yxz_fast(hx_angle_t y, hx_angle_t x, hx_angle_t z, hx_mat_t *result);

/** m by a move of v: the move is applied to the point first. The rotation is m's. Each coordinate
 * of the translation is m's and three products summed whole, then rounded down once, and it
 * wraps. v may lie in the result */
void hx_mat_translate(const hx_mat_t *m, const hx_vec3_t *v, hx_mat_t *result);

/* The view below, the roll given as the sine and cosine of the roll negated, or as 0 for no
 * roll. It checks nothing: the two below do */
void hx_priv_mat_lookat(const hx_vec3_t *eye, const hx_vec3_t *target, const hx_sincos_t *roll,
    hx_mat_t *result);

#if defined(HX_CHECKED) && HX_CHECKED
/* Whether two coordinates are under 32768 apart: their difference fits */
HX_PRIV_MATH_INLINE int
hx_priv_mat_near(hx_fix16_t a, hx_fix16_t b)
{
        const int64_t apart = (int64_t)b - a;

        return apart > INT32_MIN && apart <= INT32_MAX;
}
#endif

/* The look-at's check of its two points, on every axis */
#define HX_PRIV_MAT_LOOKAT_NEAR(function, eye, target) \
        HX_PRIV_MATH_CHECK(function, \
            hx_priv_mat_near((eye)->x, (target)->x) && \
            hx_priv_mat_near((eye)->y, (target)->y) && \
            hx_priv_mat_near((eye)->z, (target)->z), \
            "eye and target are 32768 or more apart")

/** The view of a camera at eye that looks at target: target comes out on +z, eye at (0, 0, 0).
 * The camera stays level, its x along the ground, then turns about its line of sight by roll,
 * its x toward its y. The picture turns the other way: the view is hx_mat_rotation_z of the roll
 * negated, applied behind the level view.
 *
 * Each rotation word is rounded to the nearest, and with no roll it is within 1/16384 of the exact
 * one. Each coordinate of the translation is three products summed and negated whole, then
 * rounded down once.
 *
 * Straight along y the camera has no level: it is then taken as facing +z ahead of its tilt. With
 * target at eye it faces +z. The two are under 32768 apart on every axis: past that the
 * difference does not fit and the view faces elsewhere. The checked form checks it */
HX_PRIV_MATH_INLINE void
hx_mat_lookat(const hx_vec3_t *eye, const hx_vec3_t *target, hx_angle_t roll, hx_mat_t *result)
{
        HX_PRIV_MATH_POINTER(hx_mat_lookat, eye);
        HX_PRIV_MATH_POINTER(hx_mat_lookat, target);
        HX_PRIV_MATH_POINTER(hx_mat_lookat, result);
        HX_PRIV_MAT_LOOKAT_NEAR(hx_mat_lookat, eye, target);

        if (roll == 0) {
                hx_priv_mat_lookat(eye, target, 0, result);
        } else {
                const hx_angle_t back = (hx_angle_t)-roll;
                const hx_sincos_t pair = { hx_sin(back), hx_cos(back) };

                hx_priv_mat_lookat(eye, target, &pair, result);
        }
}

/** The same with the roll by hx_sin_fast and hx_cos_fast, as hx_mat_rotation_z_fast turns */
HX_PRIV_MATH_INLINE void
hx_mat_lookat_fast(const hx_vec3_t *eye, const hx_vec3_t *target, hx_angle_t roll,
    hx_mat_t *result)
{
        HX_PRIV_MATH_POINTER(hx_mat_lookat_fast, eye);
        HX_PRIV_MATH_POINTER(hx_mat_lookat_fast, target);
        HX_PRIV_MATH_POINTER(hx_mat_lookat_fast, result);
        HX_PRIV_MAT_LOOKAT_NEAR(hx_mat_lookat_fast, eye, target);

        hx_priv_mat_lookat(eye, target,
            (roll == 0) ? 0 : &hx_priv_sincos[(uint16_t)-roll >> 4], result);
}

/** v by m. No places are lost: a 2.14 word by a 14.2 coordinate is 16.16 as it stands. Each
 * coordinate wraps */
void hx_mat_transform(const hx_mat_t *m, const hx_vtx_t *v, hx_vec3_t *result);

/** v by m's rotation alone, no translation: a direction or a normal. Each coordinate is three
 * products summed whole, then rounded down once, and it wraps. The result may be v */
void hx_mat_transform_vector(const hx_mat_t *m, const hx_vec3_t *v, hx_vec3_t *result);

/** v by m and onto a screen at that distance: x and y in pixels from the screen's centre. Returns
 * z as hx_mat_transform gives it.
 *
 * A pixel is the coordinate by distance / z, the quotient cut off as 16.16, rounded down: within
 * one of the exact pixel rounded down, on either side.
 *
 * z is above distance / 32768, and each of x and y fits 16 bits: a point too near or far off the
 * screen is the caller's to drop ahead of the call. The checked form checks the three. Uses the
 * divide unit */
hx_fix16_t hx_mat_project(const hx_mat_t *m, const hx_vtx_t *v, hx_fix16_t distance,
    hx_screen_t *result);

/** @name Batch forms
 * The batch forms: count points of source, one after another, into as many of result. Each
 * comes out as its single form gives it. A count of 0 does nothing: no pointer is read or
 * written through, and the checked form checks none. */
/** @{ */

void hx_mat_transform_batch(const hx_mat_t *m, const hx_vtx_t *source, uint32_t count,
    hx_vec3_t *result);

/** A point that hx_mat_project is not for has its z right and an x and y that mean nothing, and
 * the points around it come out as ever.
 *
 * One too near, z at or under distance / 32768, the caller drops by its z behind the call.
 *
 * One too far off the screen cannot be told from its result: its pixel is cut to 16 bits and
 * its z is as any other. With z at n or more a pixel fits while the view-space coordinate is
 * under n * 32768 / distance, so such a point is kept out ahead of the call.
 *
 * Uses the divide unit, whose overflow interrupt is taken as off, as a reset leaves it: a
 * point too near overflows it. The checked form checks that it is off, and checks no point */
void hx_mat_project_batch(const hx_mat_t *m, const hx_vtx_t *source, uint32_t count,
    hx_fix16_t distance, hx_projected_t *result);

/** @} */

/** The distance of a screen that many pixels wide that fills that angle of view, for
 * hx_mat_project. The angle is under half a turn and wide enough for the distance to stay under
 * 32768: 114 or more for a screen 352 wide. A narrower one, 0 and 1 among them, gives what the
 * divide unit gives. The checked form checks that it is under half a turn. The distance is as
 * exact as hx_tan of half the angle. Uses the divide unit */
HX_PRIV_MATH_INLINE hx_fix16_t
hx_view_distance(int32_t width, hx_angle_t angle)
{
        HX_PRIV_MATH_CHECK(hx_view_distance, (uint16_t)angle < 0x8000U,
            "angle is half a turn or more");

        const hx_fix16_t half = (hx_fix16_t)((uint32_t)width << 15);

        return hx_div(half, hx_tan((hx_angle_t)((uint16_t)angle >> 1)));
}

#ifdef __cplusplus
}
#endif

#endif /* !HX_MAT_H */
