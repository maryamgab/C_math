#include "check.h"
#include "s21_math.h"
#include "stdlib.h"
#define TOLERANCE 1e-6

START_TEST(s21_asin_test) {
  ck_assert_ldouble_nan(s21_asin(S21_INF));
  ck_assert_ldouble_nan(s21_asin(S21_NAN));
  ck_assert_ldouble_nan(s21_asin(-100));
  ck_assert_ldouble_nan(s21_asin(100));

  ck_assert_ldouble_eq_tol(s21_asin(0), asin(0), TOLERANCE);
  ck_assert_ldouble_eq_tol(s21_asin(0.0), asin(0.0), TOLERANCE);
  ck_assert_ldouble_eq_tol(s21_asin(-1), asin(-1), TOLERANCE);
  ck_assert_ldouble_eq_tol(s21_asin(1), asin(1), TOLERANCE);

  ck_assert_ldouble_eq_tol(s21_asin(0.5), asin(0.5), TOLERANCE);
  ck_assert_ldouble_eq_tol(s21_asin(-0.5), asin(-0.5), TOLERANCE);
}
END_TEST

START_TEST(s21_acos_test) {
  ck_assert_ldouble_nan(s21_acos(-1000));
  ck_assert_ldouble_nan(s21_acos(1000));
  ck_assert_ldouble_nan(s21_acos(10));
  ck_assert_ldouble_nan(s21_acos(S21_INF));
  ck_assert_ldouble_nan(s21_acos(S21_NAN));

  ck_assert_ldouble_eq_tol(s21_acos(1), acos(1), TOLERANCE);

  ck_assert_ldouble_eq_tol(s21_acos(0), acos(0), TOLERANCE);
  ck_assert_ldouble_eq_tol(s21_acos(-1), acos(-1), TOLERANCE);
  ck_assert_ldouble_eq_tol(s21_acos(0.5), acos(0.5), TOLERANCE);
  ck_assert_ldouble_eq_tol(s21_acos(-0.5), acos(-0.5), TOLERANCE);
}
END_TEST

START_TEST(s21_atan_test) {
  ck_assert_ldouble_nan(s21_atan(S21_NAN));

  ck_assert_ldouble_eq_tol(s21_atan(0), atan(0), TOLERANCE);
  ck_assert_ldouble_eq_tol(s21_atan(S21_INF), atan(S21_INF), TOLERANCE);
  ck_assert_ldouble_eq_tol(s21_atan(-S21_INF), atan(-S21_INF), TOLERANCE);
  ck_assert_ldouble_eq_tol(s21_atan(-1.2), atan(-1.2), TOLERANCE);
  ck_assert_ldouble_eq_tol(s21_atan(-100000), atan(-100000), TOLERANCE);
  ck_assert_ldouble_eq_tol(s21_atan(100000), atan(100000), TOLERANCE);
  ck_assert_ldouble_eq_tol(s21_atan(1.2), atan(1.2), TOLERANCE);
}
END_TEST

START_TEST(s21_fmod_test) {
  // edge cases
  ck_assert_ldouble_nan(s21_fmod(-S21_INF, 2.5));
  ck_assert_ldouble_nan(s21_fmod(-S21_INF, 3.7));
  ck_assert_ldouble_nan(s21_fmod(S21_INF, S21_INF));
  ck_assert_ldouble_nan(s21_fmod(S21_INF, 20));
  ck_assert_ldouble_nan(s21_fmod(-S21_INF, -S21_INF));
  ck_assert_ldouble_nan(s21_fmod(-8.2, -S21_NAN));
  ck_assert_ldouble_nan(s21_fmod(S21_NAN, 20));
  ck_assert_ldouble_nan(s21_fmod(0, 0));
  ck_assert_ldouble_nan(s21_fmod(1.0, 0));
  ck_assert_ldouble_nan(s21_fmod(-1.0, 0));
  ck_assert_ldouble_nan(s21_fmod(20, 0));
  ck_assert_ldouble_nan(s21_fmod(-20.5, 0));

  // normal
  ck_assert_ldouble_eq_tol(fmod(2893, S21_INF), s21_fmod(2893, S21_INF),
                           TOLERANCE);
  ck_assert_ldouble_eq_tol(fmod(2, -S21_INF), s21_fmod(2, -S21_INF), TOLERANCE);
  ck_assert_ldouble_eq_tol(fmod(2, S21_INF), s21_fmod(2, S21_INF), TOLERANCE);
  ck_assert_ldouble_eq_tol(fmod(1, S21_INF), s21_fmod(1, S21_INF), TOLERANCE);
  ck_assert_ldouble_eq_tol(fmod(15.5, 4.3), s21_fmod(15.5, 4.3), TOLERANCE);
  ck_assert_ldouble_eq_tol(fmod(17.123, 6.98763), s21_fmod(17.123, 6.98763),
                           TOLERANCE);
  ck_assert_ldouble_eq_tol(fmod(17.1, 6.9), s21_fmod(17.1, 6.9), TOLERANCE);
  ck_assert_ldouble_eq_tol(fmod(10, 2), s21_fmod(10, 2), TOLERANCE);
  ck_assert_ldouble_eq_tol(fmod(10, 2), s21_fmod(10, 2), TOLERANCE);
  ck_assert_ldouble_eq_tol(fmod(-10, 3), s21_fmod(-10, 3), TOLERANCE);
  ck_assert_ldouble_eq_tol(fmod(-10, -33), s21_fmod(-10, -33), TOLERANCE);
  ck_assert_ldouble_eq_tol(fmod(-10, -3), s21_fmod(-10, -3), TOLERANCE);
  ck_assert_ldouble_eq_tol(fmod(8, -3), s21_fmod(8, -3), TOLERANCE);
  ck_assert_ldouble_eq_tol(fmod(-15, 3), s21_fmod(-15, 3), TOLERANCE);
  ck_assert_ldouble_eq_tol(fmod(0, 5), s21_fmod(0, 5), TOLERANCE);
  ck_assert_ldouble_eq_tol(fmod(-10.2, 3.1), s21_fmod(-10.2, 3.1), TOLERANCE);
  ck_assert_ldouble_eq_tol(fmod(-15, 5), s21_fmod(-15, 5), TOLERANCE);
  ck_assert_ldouble_eq_tol(fmod(-12.8, -3.5), s21_fmod(-12.8, -3.5), TOLERANCE);
  ck_assert_ldouble_eq_tol(fmod(-8, -2.5), s21_fmod(-8, -2.5), TOLERANCE);
  ck_assert_ldouble_eq_tol(fmod(-1.5e6, -1.2e3), s21_fmod(-1.5e6, -1.2e3),
                           TOLERANCE);
  ck_assert_ldouble_eq_tol(fmod(-15.3, -S21_INF), s21_fmod(-15.3, -S21_INF),
                           TOLERANCE);
  ck_assert_ldouble_eq_tol(fmod(-6.4, -1.6), s21_fmod(-6.4, -1.6), TOLERANCE);
  ck_assert_ldouble_eq_tol(fmod(-1.5e8, -1.2e3), s21_fmod(-1.5e8, -1.2e3),
                           TOLERANCE);
  ck_assert_ldouble_eq_tol(fmod(-3.8, -2.7), s21_fmod(-3.8, -2.7), TOLERANCE);
}
END_TEST

START_TEST(s21_log_test) {
  // edge cases
  ck_assert_ldouble_nan(s21_log(S21_NAN));
  ck_assert_ldouble_nan(s21_log(-S21_INF));
  ck_assert_ldouble_nan(s21_log(-10.0));

  ck_assert_ldouble_infinite(s21_log(S21_INF));
  ck_assert_ldouble_infinite(s21_log(-0.0));
  ck_assert_ldouble_infinite(s21_log(0.0));

  // normal
  for (double i = 0.1; i < 0.5; i += 0.1)
    ck_assert_ldouble_eq_tol(log(i), s21_log(i), TOLERANCE);
  ck_assert_ldouble_eq_tol(log(5.234), s21_log(5.234), TOLERANCE);
  ck_assert_ldouble_eq_tol(log(3.871), s21_log(3.871), TOLERANCE);
  ck_assert_ldouble_eq_tol(log(6.512), s21_log(6.512), TOLERANCE);
  ck_assert_ldouble_eq_tol(log(8.765), s21_log(8.765), TOLERANCE);
  ck_assert_ldouble_eq_tol(log(4.219), s21_log(4.219), TOLERANCE);
  ck_assert_ldouble_eq_tol(log(7.933), s21_log(7.933), TOLERANCE);
  ck_assert_ldouble_eq_tol(log(2.687), s21_log(2.687), TOLERANCE);

  ck_assert_ldouble_eq_tol(log(654.123), s21_log(654.123), TOLERANCE);
  ck_assert_ldouble_eq_tol(log(543.654), s21_log(543.654), TOLERANCE);
  ck_assert_ldouble_eq_tol(log(432.234), s21_log(432.234), TOLERANCE);
  ck_assert_ldouble_eq_tol(log(700.234), s21_log(700.234), TOLERANCE);
  ck_assert_ldouble_eq_tol(log(712.234), s21_log(712.234), TOLERANCE);
  ck_assert_ldouble_eq_tol(log(987654.123456), s21_log(987654.123456),
                           TOLERANCE);
  ck_assert_ldouble_eq_tol(log(876543.654321), s21_log(876543.654321),
                           TOLERANCE);
  ck_assert_ldouble_eq_tol(log(765432.234567), s21_log(765432.234567),
                           TOLERANCE);
}
END_TEST

START_TEST(s21_pow_test) {
  // edge cases
  ck_assert_ldouble_nan(s21_pow(S21_NAN, -2));
  ck_assert_ldouble_nan(s21_pow(-10, -0.2));
  ck_assert_ldouble_nan(s21_pow(-10, 0.2));
  ck_assert_ldouble_infinite(s21_pow(0, -2));
  ck_assert_ldouble_infinite(s21_pow(-0, -2));
  ck_assert_ldouble_infinite(s21_pow(S21_INF, 2));
  ck_assert_ldouble_infinite(s21_pow(-S21_INF, 2));
  ck_assert_ldouble_infinite(s21_pow(S21_INF, 0.5));
  ck_assert_ldouble_infinite(s21_pow(-S21_INF, 0.5));

  // normal
  ck_assert_ldouble_eq_tol(pow(S21_INF, 0), s21_pow(S21_INF, 0), TOLERANCE);
  ck_assert_ldouble_eq_tol(pow(S21_NAN, 0), s21_pow(S21_NAN, 0), TOLERANCE);
  ck_assert_ldouble_eq_tol(pow(10, 0), s21_pow(10, 0), TOLERANCE);

  ck_assert_ldouble_eq_tol(pow(0, 2), s21_pow(0, 2), TOLERANCE);
  ck_assert_ldouble_eq_tol(pow(100, -2), s21_pow(100, -2), TOLERANCE);
  ck_assert_ldouble_eq_tol(pow(3, 2), s21_pow(3, 2), TOLERANCE);
  ck_assert_ldouble_eq_tol(pow(3, 3), s21_pow(3, 3), TOLERANCE);
  ck_assert_ldouble_eq_tol(pow(18, 34), s21_pow(18, 34), TOLERANCE);
  ck_assert_ldouble_eq_tol(pow(18, 200), s21_pow(18, 200), TOLERANCE);
  ck_assert_ldouble_eq_tol(pow(200, 18), s21_pow(200, 18), TOLERANCE);
  ck_assert_ldouble_eq_tol(pow(0, 2), s21_pow(0, 2), TOLERANCE);
  ck_assert_ldouble_eq_tol(pow(S21_INF, -2), s21_pow(S21_INF, -2), TOLERANCE);
  ck_assert_ldouble_eq_tol(pow(-S21_INF, -2), s21_pow(-S21_INF, -2), TOLERANCE);
  ck_assert_ldouble_eq_tol(pow(10, 0.5), s21_pow(10, 0.5), TOLERANCE);
  ck_assert_ldouble_eq_tol(pow(23, 1.4), s21_pow(23, 1.4), TOLERANCE);
  ck_assert_ldouble_eq_tol(pow(16, 0.5), s21_pow(16, 0.5), TOLERANCE);
}
END_TEST

START_TEST(s21_fabs_test) {
  // edge cases
  ck_assert_ldouble_nan(s21_fabs(S21_NAN));
  ck_assert_ldouble_infinite(s21_fabs(-S21_INF));
  ck_assert_ldouble_infinite(s21_fabs(S21_INF));

  // normal
  ck_assert_ldouble_eq_tol(fabs(-0.0), s21_fabs(-0.0), TOLERANCE);
  ck_assert_ldouble_eq_tol(fabs(0.0), s21_fabs(0.0), TOLERANCE);
  ck_assert_ldouble_eq_tol(fabs(1.0), s21_fabs(1.0), TOLERANCE);
  ck_assert_ldouble_eq_tol(fabs(-1.0), s21_fabs(-1.0), TOLERANCE);
  ck_assert_ldouble_eq_tol(fabs(-10.0), s21_fabs(-10.0), TOLERANCE);
  ck_assert_ldouble_eq_tol(fabs(-5.234), s21_fabs(-5.234), TOLERANCE);
  ck_assert_ldouble_eq_tol(fabs(3.871), s21_fabs(3.871), TOLERANCE);
  ck_assert_ldouble_eq_tol(fabs(-6.512), s21_fabs(-6.512), TOLERANCE);
  ck_assert_ldouble_eq_tol(fabs(-10000.424), s21_fabs(-10000.424), TOLERANCE);
  ck_assert_ldouble_eq_tol(fabs(-500.321), s21_fabs(-500.321), TOLERANCE);
}
END_TEST

START_TEST(s21_sin_test) {
  ck_assert_ldouble_nan(s21_sin(S21_INF));
  ck_assert_ldouble_nan(s21_sin(S21_NAN));
  ck_assert_ldouble_eq_tol(s21_sin(0.0), sin(0.0), TOLERANCE);
  ck_assert_ldouble_eq_tol(s21_sin(0.5), sin(0.5), TOLERANCE);
  ck_assert_ldouble_eq_tol(s21_sin(-0.5), sin(-0.5), TOLERANCE);
  ck_assert_ldouble_eq_tol(s21_sin(-1), sin(-1), TOLERANCE);
  ck_assert_ldouble_eq_tol(s21_sin(1), sin(1), TOLERANCE);
  ck_assert_ldouble_eq_tol(s21_sin(-3), sin(-3), TOLERANCE);
  ck_assert_ldouble_eq_tol(s21_sin(3), sin(3), TOLERANCE);
  ck_assert_ldouble_eq_tol(s21_sin(1000), sin(1000), TOLERANCE);
  ck_assert_ldouble_eq_tol(s21_sin(-1000), sin(-1000), TOLERANCE);
  ck_assert_ldouble_eq_tol(s21_sin(-1000000), sin(-1000000), TOLERANCE);
}
END_TEST

START_TEST(s21_cos_test) {
  ck_assert_ldouble_nan(s21_cos(S21_INF));
  ck_assert_ldouble_nan(s21_cos(S21_INF));

  ck_assert_ldouble_eq_tol(s21_cos(0.0), cos(0.0), TOLERANCE);
  ck_assert_ldouble_eq_tol(s21_cos(-0.5), cos(-0.5), TOLERANCE);
  ck_assert_ldouble_eq_tol(s21_cos(-1), cos(-1), TOLERANCE);
  ck_assert_ldouble_eq_tol(s21_cos(1), cos(1), TOLERANCE);
  ck_assert_ldouble_eq_tol(s21_cos(-2), cos(-2), TOLERANCE);
  ck_assert_ldouble_eq_tol(s21_cos(2), cos(2), TOLERANCE);
  ck_assert_ldouble_eq_tol(s21_cos(20), cos(20), TOLERANCE);
}
END_TEST

START_TEST(s21_tan_test) {
  ck_assert_ldouble_nan(s21_tan(S21_INF));
  ck_assert_ldouble_nan(s21_tan(S21_NAN));

  ck_assert_ldouble_eq_tol(s21_tan(0), tan(0), TOLERANCE);
  ck_assert_ldouble_eq_tol(s21_tan(-1.2), tan(-1.2), TOLERANCE);
  ck_assert_ldouble_eq_tol(s21_tan(-100000), tan(-100000), TOLERANCE);
  ck_assert_ldouble_eq_tol(s21_tan(100000), tan(100000), TOLERANCE);
  ck_assert_ldouble_eq_tol(s21_tan(1.2), tan(1.2), TOLERANCE);
}
END_TEST

START_TEST(s21_ceil_test) {
  ck_assert_ldouble_nan(s21_ceil(S21_NAN));
  ck_assert_ldouble_infinite(s21_ceil(S21_INF));

  ck_assert_ldouble_eq_tol(s21_ceil(78985655.5), 78985656.0, TOLERANCE);
  ck_assert_ldouble_eq_tol(s21_ceil(-0.0000009), -0.0, TOLERANCE);
  ck_assert_ldouble_eq_tol(s21_ceil(-0.0), -0.0, TOLERANCE);
  ck_assert_ldouble_eq_tol(s21_ceil(0.0), 0.0, TOLERANCE);
  ck_assert_ldouble_eq_tol(s21_ceil(1.000001), 2.0, TOLERANCE);
  ck_assert_ldouble_eq_tol(s21_ceil(-0.99999), 0.0, TOLERANCE);
}
END_TEST

START_TEST(s21_floor_test) {
  ck_assert_ldouble_nan(s21_floor(S21_NAN));
  ck_assert_ldouble_infinite(s21_floor(S21_INF));

  ck_assert_ldouble_eq_tol(s21_floor(78985655.5), 78985655.0, TOLERANCE);
  ck_assert_ldouble_eq_tol(s21_floor(-0.000009), -1.0, TOLERANCE);
  ck_assert_ldouble_eq_tol(s21_floor(-0.0), -0.0, TOLERANCE);
  ck_assert_ldouble_eq_tol(s21_floor(0.0), 0.0, TOLERANCE);
  ck_assert_ldouble_eq_tol(s21_floor(1.000001), 1.0, TOLERANCE);
  ck_assert_ldouble_eq_tol(s21_floor(-0.99999), -1.0, TOLERANCE);

  ck_assert_ldouble_eq_tol(s21_floor(-1234), floor(-1234), TOLERANCE);
}
END_TEST

START_TEST(s21_sqrt_test) {
  ck_assert_ldouble_nan(s21_sqrt(-4748));
  ck_assert_ldouble_nan(s21_sqrt(-0.73838));
  ck_assert_ldouble_infinite(s21_sqrt(S21_INF));

  ck_assert_ldouble_eq_tol(sqrt(4.0), s21_sqrt(4.0), TOLERANCE);
  ck_assert_ldouble_eq_tol(sqrt(0.0049), s21_sqrt(0.0049), TOLERANCE);
  ck_assert_ldouble_eq_tol(sqrt(0.0), s21_sqrt(0.0), TOLERANCE);
  ck_assert_ldouble_eq_tol(sqrt(46764.47), s21_sqrt(46764.47), TOLERANCE);
}
END_TEST

START_TEST(s21_abs_test) {
  ck_assert_int_eq(s21_abs(-1000), abs(-1000));
  ck_assert_int_eq(s21_abs(1000), abs(1000));
  ck_assert_int_eq(s21_abs(0), abs(0));
  ck_assert_int_eq(s21_abs(-0), abs(-0));
  ck_assert_int_eq(s21_abs(-1), abs(-1));
}
END_TEST

START_TEST(s21_exp_test) {
  ck_assert_ldouble_eq_tol(exp(-S21_INF), s21_exp(-S21_INF), TOLERANCE);
  ck_assert_ldouble_eq_tol(s21_exp(0.0), exp(0.0), TOLERANCE);
  ck_assert_ldouble_eq_tol(s21_exp(-0.0), exp(-0.0), TOLERANCE);
  ck_assert_ldouble_eq_tol(s21_exp(3.0), exp(3.0), TOLERANCE);
  ck_assert_ldouble_eq_tol(s21_exp(-3.0), exp(-3.0), TOLERANCE);
  ck_assert_ldouble_eq_tol(s21_exp(-1.0), exp(-1.0), TOLERANCE);

  for (int i = 0; i > -100; i--)
    ck_assert_ldouble_eq_tol(s21_exp(i), exp(i), TOLERANCE);

  for (int i = 0; i < 22; i++)
    ck_assert_ldouble_eq_tol(s21_exp(i), exp(i), TOLERANCE);
}
END_TEST

Suite *s21_math_suite(void) {
  Suite *s;
  TCase *tc_core;

  s = suite_create("s21_math");

  tc_core = tcase_create("Core");

  tcase_add_test(tc_core, s21_fmod_test);
  tcase_add_test(tc_core, s21_fabs_test);
  tcase_add_test(tc_core, s21_log_test);
  tcase_add_test(tc_core, s21_pow_test);
  tcase_add_test(tc_core, s21_sin_test);
  tcase_add_test(tc_core, s21_cos_test);
  tcase_add_test(tc_core, s21_tan_test);
  tcase_add_test(tc_core, s21_ceil_test);
  tcase_add_test(tc_core, s21_floor_test);
  tcase_add_test(tc_core, s21_sqrt_test);
  tcase_add_test(tc_core, s21_abs_test);
  tcase_add_test(tc_core, s21_exp_test);

  tcase_add_test(tc_core, s21_asin_test);
  tcase_add_test(tc_core, s21_acos_test);
  tcase_add_test(tc_core, s21_atan_test);
  suite_add_tcase(s, tc_core);

  return s;
}

int main(void) {
  int number_failed;
  Suite *s = s21_math_suite();
  SRunner *sr = srunner_create(s);

  srunner_run_all(sr, CK_NORMAL);
  number_failed = srunner_ntests_failed(sr);
  srunner_free(sr);
  return (!number_failed) ? EXIT_SUCCESS : EXIT_FAILURE;
}