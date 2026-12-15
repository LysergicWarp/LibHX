#include <stdint.h>
#include <string.h>

#include <hx/check.h>
#include <hx/math.h>
#include <hx/test.h>

/* libhxmath's checks for a null pointer, in every function of it that takes a pointer, and
 * each function's result with the checks in.
 *
 * A row for each function. In both forms: the function is called with every pointer there,
 * it returns, and what it gave is what the row wants, the same in the two forms. In the
 * checked form each of its pointers in turn is null too, the others there, and has 3 bits:
 * the check failed, with the function's name and the pointer's in its message, and from a
 * place within the function that made the call.
 *
 * A failed check calls hx_priv_check_argument. This program links one of its own in place
 * of the runtime's (catch.sx), which keeps the message and the place and comes back. So one
 * run makes every call in turn.
 *
 * Two tests build this, one of them without optimisation: a function of the library's
 * headers gives the same result there, and the place of its failed check is still within
 * the function that made the call. */

uint32_t check_try(void (*call)(void));

/* What catch.sx keeps: check_try's stack pointer, and a failed check's message and place */
uint32_t check_stack;
const char *check_message;
uint32_t check_place;

#define FAILED 1U
#define MESSAGE 2U
#define PLACE 4U

/* A pointer's 3 bits in a row, and the bit of the call with every pointer there */
#define BITS 3U
#define RESULT 0x200U

/* A call's function is no longer than this, and the place is within it */
#define CALL_SIZE 0x240U

/* What the calls are given. The names reach past this file, so the compiler does not know
 * the values at a call */
hx_mat_t check_left = {
        .rotation = {
                { HX_FIX14(0.36), HX_FIX14(0.48), HX_FIX14(-0.8) },
                { HX_FIX14(-0.8), HX_FIX14(0.6), HX_FIX14(0.0) },
                { HX_FIX14(0.48), HX_FIX14(0.64), HX_FIX14(0.6) }
        },
        .unused = 0,
        .translation = { HX_FIX16(3.5), HX_FIX16(-12.25), HX_FIX16(40.0) }
};
hx_mat_t check_right = {
        .rotation = {
                { HX_FIX14(0.0), HX_FIX14(-0.6), HX_FIX14(0.8) },
                { HX_FIX14(1.0), HX_FIX14(0.0), HX_FIX14(0.0) },
                { HX_FIX14(0.0), HX_FIX14(0.8), HX_FIX14(0.6) }
        },
        .unused = 0,
        .translation = { HX_FIX16(-7.0), HX_FIX16(0.125), HX_FIX16(21.75) }
};
hx_vec3_t check_first = { HX_FIX16(1.5), HX_FIX16(-2.25), HX_FIX16(3.0) };
hx_vec3_t check_second = { HX_FIX16(-0.5), HX_FIX16(4.0), HX_FIX16(0.75) };
hx_vec2_t check_flat_first = { HX_FIX16(3.0), HX_FIX16(-4.5) };
hx_vec2_t check_flat_second = { HX_FIX16(-1.25), HX_FIX16(0.5) };
hx_sincos_t check_turn = { HX_FIX14(0.6), HX_FIX14(0.8) };

#define POINTS 3

hx_vtx_t check_points[POINTS] = {
        { HX_FIX2(2.0), HX_FIX2(1.0), HX_FIX2(3.0) },
        { HX_FIX2(-4.25), HX_FIX2(6.5), HX_FIX2(10.0) },
        { HX_FIX2(0.75), HX_FIX2(-3.0), HX_FIX2(-5.5) }
};
hx_angle_t check_angle = HX_DEG(33.0);
hx_angle_t check_other = HX_DEG(-110.0);
hx_angle_t check_third = HX_DEG(250.0);
hx_fix16_t check_scalar = HX_FIX16(-1.75);
hx_fix16_t check_distance = HX_FIX16(160.0);
uint32_t check_count = POINTS;
uint32_t check_none;

/* What the calls give. Cleared ahead of a call, and folded whole behind it */
static struct {
        hx_mat_t matrix;
        hx_vec3_t vector;
        hx_vec2_t flat;
        hx_sincos_t pair;
        hx_screen_t screen;
        hx_vec3_t vectors[POINTS];
        hx_projected_t projected[POINTS];
        uint64_t wide;
        uint32_t value;
} out;

/* A null pointer the compiler does not know the value of */
static void * volatile nothing;

/* The pointer a round leaves out, counted from 0. NONE for the round that leaves none */
#define NONE 3U

static uint32_t missing;

/* A pointer of a call: null in the round that leaves it out */
#define ARG(index, pointer) ((missing == (index)) ? (typeof(pointer))nothing : (pointer))

/* Set after a call, so the call is no jump out of its function */
static volatile uint32_t returned;

#define CALL(function, ...) \
        static void \
        call_##function(void) \
        { \
                __VA_ARGS__; \
                returned = 1; \
        }

CALL(hx_mat_identity, hx_mat_identity(ARG(0, &out.matrix)))
CALL(hx_mat_zero, hx_mat_zero(ARG(0, &out.matrix)))
CALL(hx_mat_mul, hx_mat_mul(ARG(0, &check_left), ARG(1, &check_right), ARG(2, &out.matrix)))
CALL(hx_mat_mul_round,
    hx_mat_mul_round(ARG(0, &check_left), ARG(1, &check_right), ARG(2, &out.matrix)))
CALL(hx_mat_transpose, hx_mat_transpose(ARG(0, &check_left), ARG(1, &out.matrix)))
CALL(hx_mat_invert_rigid, hx_mat_invert_rigid(ARG(0, &check_left), ARG(1, &out.matrix)))
CALL(hx_mat_rotate_x_sincos,
    hx_mat_rotate_x_sincos(ARG(0, &check_left), ARG(1, &check_turn), ARG(2, &out.matrix)))
CALL(hx_mat_rotate_y_sincos,
    hx_mat_rotate_y_sincos(ARG(0, &check_left), ARG(1, &check_turn), ARG(2, &out.matrix)))
CALL(hx_mat_rotate_z_sincos,
    hx_mat_rotate_z_sincos(ARG(0, &check_left), ARG(1, &check_turn), ARG(2, &out.matrix)))
CALL(hx_mat_rotate_x, hx_mat_rotate_x(ARG(0, &check_left), check_angle, ARG(1, &out.matrix)))
CALL(hx_mat_rotate_y, hx_mat_rotate_y(ARG(0, &check_left), check_angle, ARG(1, &out.matrix)))
CALL(hx_mat_rotate_z, hx_mat_rotate_z(ARG(0, &check_left), check_angle, ARG(1, &out.matrix)))
CALL(hx_mat_rotate_x_fast,
    hx_mat_rotate_x_fast(ARG(0, &check_left), check_angle, ARG(1, &out.matrix)))
CALL(hx_mat_rotate_y_fast,
    hx_mat_rotate_y_fast(ARG(0, &check_left), check_angle, ARG(1, &out.matrix)))
CALL(hx_mat_rotate_z_fast,
    hx_mat_rotate_z_fast(ARG(0, &check_left), check_angle, ARG(1, &out.matrix)))
CALL(hx_mat_rotation_x, hx_mat_rotation_x(check_angle, ARG(0, &out.matrix)))
CALL(hx_mat_rotation_y, hx_mat_rotation_y(check_angle, ARG(0, &out.matrix)))
CALL(hx_mat_rotation_z, hx_mat_rotation_z(check_angle, ARG(0, &out.matrix)))
CALL(hx_mat_rotation_x_fast, hx_mat_rotation_x_fast(check_angle, ARG(0, &out.matrix)))
CALL(hx_mat_rotation_y_fast, hx_mat_rotation_y_fast(check_angle, ARG(0, &out.matrix)))
CALL(hx_mat_rotation_z_fast, hx_mat_rotation_z_fast(check_angle, ARG(0, &out.matrix)))
CALL(hx_mat_rotation_yxz,
    hx_mat_rotation_yxz(check_angle, check_other, check_third, ARG(0, &out.matrix)))
CALL(hx_mat_rotation_yxz_fast,
    hx_mat_rotation_yxz_fast(check_angle, check_other, check_third, ARG(0, &out.matrix)))
CALL(hx_mat_translate,
    hx_mat_translate(ARG(0, &check_left), ARG(1, &check_first), ARG(2, &out.matrix)))
CALL(hx_mat_lookat,
    hx_mat_lookat(ARG(0, &check_first), ARG(1, &check_second), check_angle,
        ARG(2, &out.matrix)))
CALL(hx_mat_lookat_fast,
    hx_mat_lookat_fast(ARG(0, &check_first), ARG(1, &check_second), check_angle,
        ARG(2, &out.matrix)))
CALL(hx_mat_transform,
    hx_mat_transform(ARG(0, &check_left), ARG(1, &check_points[1]), ARG(2, &out.vector)))
CALL(hx_mat_transform_vector,
    hx_mat_transform_vector(ARG(0, &check_left), ARG(1, &check_first), ARG(2, &out.vector)))
CALL(hx_mat_project,
    out.value = (uint32_t)hx_mat_project(ARG(0, &check_left), ARG(1, &check_points[1]),
        check_distance, ARG(2, &out.screen)))
CALL(hx_mat_transform_batch,
    hx_mat_transform_batch(ARG(0, &check_left), ARG(1, &check_points[0]), check_count,
        ARG(2, &out.vectors[0])))
CALL(hx_mat_project_batch,
    hx_mat_project_batch(ARG(0, &check_left), ARG(1, &check_points[0]), check_count,
        check_distance, ARG(2, &out.projected[0])))

CALL(hx_vec3_add, hx_vec3_add(ARG(0, &check_first), ARG(1, &check_second), ARG(2, &out.vector)))
CALL(hx_vec3_sub, hx_vec3_sub(ARG(0, &check_first), ARG(1, &check_second), ARG(2, &out.vector)))
CALL(hx_vec3_scale, hx_vec3_scale(ARG(0, &check_first), check_scalar, ARG(1, &out.vector)))
CALL(hx_vec3_add_scaled,
    hx_vec3_add_scaled(ARG(0, &check_first), ARG(1, &check_second), check_scalar,
        ARG(2, &out.vector)))
CALL(hx_vec3_dot,
    out.value = (uint32_t)hx_vec3_dot(ARG(0, &check_first), ARG(1, &check_second)))
CALL(hx_vec3_length_squared, out.wide = hx_vec3_length_squared(ARG(0, &check_first)))
CALL(hx_vec3_length_squared_fix16,
    out.value = (uint32_t)hx_vec3_length_squared_fix16(ARG(0, &check_first)))
CALL(hx_vec3_length, out.value = (uint32_t)hx_vec3_length(ARG(0, &check_first)))
CALL(hx_vec3_length_fast, out.value = (uint32_t)hx_vec3_length_fast(ARG(0, &check_first)))
CALL(hx_vec3_distance,
    out.value = (uint32_t)hx_vec3_distance(ARG(0, &check_first), ARG(1, &check_second)))
CALL(hx_vec3_cross,
    hx_vec3_cross(ARG(0, &check_first), ARG(1, &check_second), ARG(2, &out.vector)))
CALL(hx_vec3_normalize, hx_vec3_normalize(ARG(0, &check_first), ARG(1, &out.vector)))
CALL(hx_vec3_normalize_round,
    hx_vec3_normalize_round(ARG(0, &check_first), ARG(1, &out.vector)))

CALL(hx_vec2_add,
    hx_vec2_add(ARG(0, &check_flat_first), ARG(1, &check_flat_second), ARG(2, &out.flat)))
CALL(hx_vec2_sub,
    hx_vec2_sub(ARG(0, &check_flat_first), ARG(1, &check_flat_second), ARG(2, &out.flat)))
CALL(hx_vec2_scale, hx_vec2_scale(ARG(0, &check_flat_first), check_scalar, ARG(1, &out.flat)))
CALL(hx_vec2_add_scaled,
    hx_vec2_add_scaled(ARG(0, &check_flat_first), ARG(1, &check_flat_second), check_scalar,
        ARG(2, &out.flat)))
CALL(hx_vec2_dot,
    out.value = (uint32_t)hx_vec2_dot(ARG(0, &check_flat_first), ARG(1, &check_flat_second)))
CALL(hx_vec2_cross,
    out.value = (uint32_t)hx_vec2_cross(ARG(0, &check_flat_first), ARG(1, &check_flat_second)))
CALL(hx_vec2_length_squared, out.wide = hx_vec2_length_squared(ARG(0, &check_flat_first)))
CALL(hx_vec2_length_squared_fix16,
    out.value = (uint32_t)hx_vec2_length_squared_fix16(ARG(0, &check_flat_first)))
CALL(hx_vec2_length, out.value = (uint32_t)hx_vec2_length(ARG(0, &check_flat_first)))
CALL(hx_vec2_distance,
    out.value = (uint32_t)hx_vec2_distance(ARG(0, &check_flat_first),
        ARG(1, &check_flat_second)))
CALL(hx_vec2_normalize, hx_vec2_normalize(ARG(0, &check_flat_first), ARG(1, &out.flat)))
CALL(hx_vec2_normalize_round,
    hx_vec2_normalize_round(ARG(0, &check_flat_first), ARG(1, &out.flat)))

CALL(hx_sincos, hx_sincos(check_angle, ARG(0, &out.pair)))
CALL(hx_sincos_fast, hx_sincos_fast(check_angle, ARG(0, &out.pair)))

/* With a count of 0 a batch form reads and writes nothing, and a null pointer is no error */
CALL(none_transform_batch,
    hx_mat_transform_batch((const hx_mat_t *)nothing, (const hx_vtx_t *)nothing, check_none,
        (hx_vec3_t *)nothing))
CALL(none_project_batch,
    hx_mat_project_batch((const hx_mat_t *)nothing, (const hx_vtx_t *)nothing, check_none,
        check_distance, (hx_projected_t *)nothing))

/* A function: its call, its pointers by their names in its header, in the order ARG counts
 * them, and the fold of what its call gives.
 *
 * The fold a row wants is the one the plain form gave when the row was written. The row
 * holds that a check changes no result. It is no test of the result itself */
struct function {
        const char *name;
        void (*call)(void);
        const char *pointers[NONE];
        uint32_t wanted;
};

#define ROW(function, wanted, ...) { #function, call_##function, { __VA_ARGS__ }, wanted }

static const struct function functions[] = {
        ROW(hx_mat_identity, 0x35F99B55, "result"),
        ROW(hx_mat_zero, 0xE19E2F15, "result"),
        ROW(hx_mat_mul, 0xC87BB90E, "a", "b", "result"),
        ROW(hx_mat_mul_round, 0x4CA7486F, "a", "b", "result"),
        ROW(hx_mat_transpose, 0xABB1B7AA, "m", "result"),
        ROW(hx_mat_invert_rigid, 0x085B708A, "m", "result"),
        ROW(hx_mat_rotate_x_sincos, 0xE80338E8, "m", "turn", "result"),
        ROW(hx_mat_rotate_y_sincos, 0x6E005BCF, "m", "turn", "result"),
        ROW(hx_mat_rotate_z_sincos, 0x061D35AE, "m", "turn", "result"),
        ROW(hx_mat_rotate_x, 0x0BD9DCFC, "m", "result"),
        ROW(hx_mat_rotate_y, 0xCFBB6968, "m", "result"),
        ROW(hx_mat_rotate_z, 0xC2B50C03, "m", "result"),
        ROW(hx_mat_rotate_x_fast, 0xF0E057F3, "m", "result"),
        ROW(hx_mat_rotate_y_fast, 0x3C59F803, "m", "result"),
        ROW(hx_mat_rotate_z_fast, 0x19B2DF7A, "m", "result"),
        ROW(hx_mat_rotation_x, 0x0C1DE184, "result"),
        ROW(hx_mat_rotation_y, 0x4E5852D0, "result"),
        ROW(hx_mat_rotation_z, 0xE8E31864, "result"),
        ROW(hx_mat_rotation_x_fast, 0x8561CE0A, "result"),
        ROW(hx_mat_rotation_y_fast, 0x95B8A3BE, "result"),
        ROW(hx_mat_rotation_z_fast, 0xD7F236AA, "result"),
        ROW(hx_mat_rotation_yxz, 0x2CD9B9FC, "result"),
        ROW(hx_mat_rotation_yxz_fast, 0xCF598971, "result"),
        ROW(hx_mat_translate, 0x9274848B, "m", "v", "result"),
        ROW(hx_mat_lookat, 0x6FB30999, "eye", "target", "result"),
        ROW(hx_mat_lookat_fast, 0xA1549DE9, "eye", "target", "result"),
        ROW(hx_mat_transform, 0xB416B7D1, "m", "v", "result"),
        ROW(hx_mat_transform_vector, 0x0B722C3C, "m", "v", "result"),
        ROW(hx_mat_project, 0xF010D62C, "m", "v", "result"),
        ROW(hx_mat_transform_batch, 0xBBF4EC17, "m", "source", "result"),
        ROW(hx_mat_project_batch, 0x454D2CC1, "m", "source", "result"),

        ROW(hx_vec3_add, 0x9C0CA7A4, "a", "b", "result"),
        ROW(hx_vec3_sub, 0x37972999, "a", "b", "result"),
        ROW(hx_vec3_scale, 0xBFA1DB4D, "v", "result"),
        ROW(hx_vec3_add_scaled, 0x655215CD, "a", "b", "result"),
        ROW(hx_vec3_dot, 0xE61392D2, "a", "b"),
        ROW(hx_vec3_length_squared, 0x4AD049B5, "v"),
        ROW(hx_vec3_length_squared_fix16, 0x13A9EE15, "v"),
        ROW(hx_vec3_length, 0xC31606F1, "v"),
        ROW(hx_vec3_length_fast, 0xE60361E9, "v"),
        ROW(hx_vec3_distance, 0xF4130FA3, "a", "b"),
        ROW(hx_vec3_cross, 0x6E802BC8, "a", "b", "result"),
        ROW(hx_vec3_normalize, 0x5B5F90ED, "v", "result"),
        ROW(hx_vec3_normalize_round, 0x6A91C23A, "v", "result"),

        ROW(hx_vec2_add, 0x51C3C581, "a", "b", "result"),
        ROW(hx_vec2_sub, 0xCC22E703, "a", "b", "result"),
        ROW(hx_vec2_scale, 0x701D32C1, "v", "result"),
        ROW(hx_vec2_add_scaled, 0x71874D83, "a", "b", "result"),
        ROW(hx_vec2_dot, 0x698360BC, "a", "b"),
        ROW(hx_vec2_cross, 0x663EF827, "a", "b"),
        ROW(hx_vec2_length_squared, 0xD8949A7E, "v"),
        ROW(hx_vec2_length_squared_fix16, 0x421A79D6, "v"),
        ROW(hx_vec2_length, 0xBE1A370E, "v"),
        ROW(hx_vec2_distance, 0xF3612CF0, "a", "b"),
        ROW(hx_vec2_normalize, 0xF50F5D22, "v", "result"),
        ROW(hx_vec2_normalize_round, 0x64805149, "v", "result"),

        ROW(hx_sincos, 0x7F3DDE80, "result"),
        ROW(hx_sincos_fast, 0x9A3B5EC9, "result")
};

/* Where text goes on behind part, when it starts with it */
static const char *
after(const char *text, const char *part)
{
        if (text == NULL) {
                return NULL;
        }
        while (*part != '\0') {
                if (*text != *part) {
                        return NULL;
                }
                text++;
                part++;
        }
        return text;
}

/* Whether a message is a failed check's, with the function's name and the pointer's */
static uint32_t
names(const char *message, const char *function, const char *pointer)
{
        const char *rest = after(message, "Check failed in ");

        rest = after(rest, function);
        rest = after(rest, "\n");
        rest = after(rest, pointer);
        rest = after(rest, " is a null pointer");
        return rest != NULL && *rest == '\0';
}

/* What the calls gave, every byte of it */
static uint32_t
folded(void)
{
        const uint8_t *bytes = (const uint8_t *)&out;
        uint32_t fold = 0x811C9DC5U;

        for (uint32_t index = 0; index < sizeof(out); index++) {
                fold = (fold ^ bytes[index]) * 0x01000193U;
        }
        return fold;
}

/* A function's row. The row's name is the function's without its hx_. When what the call
 * gave is not what the row wants, a note of the same name has it */
static void
row(const struct function *function)
{
        uint32_t got = 0;
        uint32_t wanted = RESULT;
        uint32_t fold;
        uint32_t failed;

        /* The rounds that leave a pointer out are the checked form's alone */
        for (uint32_t index = 0;
            HX_CHECKED && index < NONE && function->pointers[index] != NULL; index++) {
                uint32_t bits = 0;

                missing = index;
                check_message = "";
                check_place = 0;
                if (check_try(function->call)) {
                        bits |= FAILED;
                }
                if (names(check_message, function->name, function->pointers[index])) {
                        bits |= MESSAGE;
                }
                if (check_place - (uint32_t)(uintptr_t)function->call < CALL_SIZE) {
                        bits |= PLACE;
                }
                got |= bits << (BITS * index);
                wanted |= (FAILED | MESSAGE | PLACE) << (BITS * index);
        }

        missing = NONE;
        memset(&out, 0, sizeof(out));
        returned = 0;
        failed = check_try(function->call);
        fold = folded();
        if (!failed && returned && fold == function->wanted) {
                got |= RESULT;
        } else {
                hx_test_note(function->name + 3, fold);
        }
        hx_test_equal(function->name + 3, got, wanted);
}

/* A call that is to return */
static void
holds(const char *name, void (*call)(void))
{
        uint32_t failed;

        returned = 0;
        failed = check_try(call);
        hx_test_equal(name, failed | (returned << 1), 2);
}

int
main(void)
{
        for (uint32_t index = 0; index < sizeof(functions) / sizeof(functions[0]); index++) {
                row(&functions[index]);
        }

        holds("none.transform_batch", call_none_transform_batch);
        holds("none.project_batch", call_none_project_batch);

        hx_test_end();
        hx_test_show();
        for (;;) {
        }
}
