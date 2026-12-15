/** @file
 * libhxmath: fixed-point math for the SH-2.
 *
 * Conventions, the same in every function:
 * - x right, y down, z into the screen.
 * - An angle is 65536 a turn. A positive one turns x toward y, y toward z, z toward x.
 * - A matrix is applied as a row times the point, plus the translation.
 * - The result is the last argument. An aggregate comes back through it, a scalar by value.
 * - The plain name drops the places it cannot keep: a product or a shift rounds down, a quotient
 *   rounds toward zero. A _round form is to the nearest: a half goes up where the plain name
 *   rounds down, and away from zero where it rounds toward zero.
 * - A function that approximates states how close it is. The sine, cosine, tangent, atan2 and the
 *   rotation hx_mat_lookat builds are to the nearest.
 * - The plain name does not saturate. A form that does says so in its name. The tangent gives its
 *   largest value where it has none.
 * - The plain name is accurate. A _fast form gives up accuracy for speed, by its name.
 * - SR's S bit is clear when a function is called. MACH and MACL are not kept.
 * - No pointer a function is given is a null pointer. A batch form given a count of 0 reads
 *   and writes through none of its pointers.
 *
 * The checked form of a build (libhxrt's <hx/check.h>) checks what a function is given, and
 * ends on the fatal error screen with the function's name and what is wrong. The plain form
 * checks nothing. The checks:
 * - Every pointer, for a null pointer. A batch form given a count of 0 checks nothing.
 * - SR's S bit, in each function whose result depends on it: hx_vec2_dot, hx_vec3_dot, the
 *   squared lengths, hx_vec2_length, hx_vec3_length, hx_vec3_length_fast, hx_mat_mul,
 *   hx_mat_mul_round, hx_mat_invert_rigid, hx_mat_transform, hx_mat_project and the two batch
 *   forms.
 * - A result that is an operand, in hx_mat_mul, hx_mat_mul_round and hx_vec3_cross.
 * - hx_clamp's bounds, hx_view_distance's angle, and how far apart the two points of
 *   hx_mat_lookat and hx_mat_lookat_fast are.
 * - hx_mat_project's point: its z, and that each pixel fits 16 bits.
 * - The divide unit's overflow interrupt, in hx_mat_project_batch. No point of a batch is
 *   checked.
 *
 * Not checked: that a function that uses the divide unit is called outside an interrupt
 * handler, that no divide comes between a start and its collect, that hx_mat_invert_rigid's
 * matrix does not scale, and operands that overlap in part. */

#ifndef HX_MATH_H
#define HX_MATH_H

#include <hx/types.h>
#include <hx/fix16.h>
#include <hx/trig.h>
#include <hx/vec2.h>
#include <hx/vec3.h>
#include <hx/mat.h>

#endif /* !HX_MATH_H */
