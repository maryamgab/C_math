#include "s21_math.h"

#include "float.h"

static long double exp_by_squaring(double x, int n);
static long double Taylor_series(long double x);
static long double Newtone_method(long double x);

int s21_abs(int x) { return x > 0 ? x : -x; }
long double s21_fabs(double x) { return x >= 0 ? x : -x; }

long double s21_exp(double x) {
  long double add_value = 1.0;
  long double series = 1.0;
  long double i = 1.0;
  if (s21_isinf(x) || x < -30) {
    series = (x > 0) ? x : 0.0;
  } else if (x != x) {
    series = S21_NAN;
  } else {
    while (s21_fabs(add_value) > S21_EPSILON) {
      add_value *= x / i;
      i++;
      series += add_value;
      if (series > DBL_MAX) {
        series = S21_INF;
        break;
      }
    }
  }
  return series;
}

long double s21_fmod(const double x, const double y) {
  long double result = 0.0;
  if (!s21_isinf(x) && s21_isinf(y))
    result = x;
  else if ((y == 0.0) || (s21_isinf(x)))
    result = S21_NAN;
  else {
    long double q = (double)((long long)(x / y));
    result = (long double)x - (long double)y * q;
  }
  return result;
}

long double s21_log(const double x) {
  long double result = 0.0;
  if (s21_isnan(x) || x < 0.0)
    result = S21_NAN;
  else if (s21_isinf(x) || x == 0.0)
    result = S21_INF;
  else
    result = (x > 0.4) ? Taylor_series(x) : Newtone_method(x);
  return result;
}

long double s21_pow(double base, double exp) {
  double result = 0.0;
  if (s21_isinf(base) && exp > 0) {
    result = S21_INF;
  } else {
    int intPart = (int)exp;
    double floatPart = exp - intPart;

    result = exp_by_squaring(base, intPart);

    if (floatPart) result *= s21_exp(floatPart * s21_log(base));
  }

  return result;
}

static long double exp_by_squaring(double x, int n) {
  long double result = 0.0;
  if (n == 0 || x == 1)
    result = 1;
  else if (n < 0)
    result = exp_by_squaring(1.0 / x, -n);
  else if (n % 2 == 0)
    result = exp_by_squaring(x * x, n / 2);
  else
    result = x * exp_by_squaring(x * x, (n - 1) / 2);

  return result;
}

static long double Taylor_series(long double x) {
  // Нормализация значений x, приведение к диапазону [0.5, 1.0)
  long long int N = 0;
  while (x >= 1.0) {
    x /= 2.0;
    N++;
  }

  long double y = x - 1.0;
  long double term = y;
  long double sum = 0.0;

  for (int i = 1; i < 50; ++i) {
    sum += term / i;
    term *= -y;
  }
  return sum + N * S21_LN2;
}

static long double Newtone_method(long double x) {
  long double y = x - 1.0;
  long double term = y;

  do {
    y = term;
    term = y + 2 * (x - s21_exp(y)) / (x + s21_exp(y));
  } while (s21_fabs(term - y) > S21_EPSILON);

  return term;
}

long double s21_sin(double x) {
  x = s21_fmod(x, 2 * S21_PI);
  long double result = 0.0;
  long double term = x;
  long double numerator = x;
  long double denominator = 1.0;
  int sign = 1;

  for (int i = 1; i <= 10000; i++) {
    result += sign * term;
    numerator *= x * x;
    denominator *= (2 * i) * (2 * i + 1);
    term = numerator / denominator;
    if (s21_fabs(term) < S21_EPSILON) {
      break;
    }
    sign *= -1;
  }

  return result;
}

long double s21_cos(double x) {
  x = s21_fmod(x, 2 * S21_PI);
  double result = 0.0;
  result = s21_sin(S21_PI / 2 - x);
  return result;
}

long double s21_tan(double x) {
  x = s21_fmod(x, 2 * S21_PI);
  double result = s21_sin(x) / s21_cos(x);
  return result;
}

long double s21_ceil(double x) {
  long double result = 0.0;
  if (s21_isnan(x))
    result = S21_NAN;
  else if (s21_isinf(x))
    result = S21_INF;
  else {
    long double res = (long long int)x;
    if (x > res && x > 0) res += 1;
    if (res == 0 && x < 0) res = -res;
    result = res;
  }
  return result;
}

long double s21_floor(double x) {
  long double result = 0.0;
  if (s21_isnan(x))
    result = S21_NAN;
  else if (s21_isinf(x))
    result = S21_INF;
  else {
    long double res = (long long int)x;
    result = (x >= res || x >= 0) ? (res) : (res - 1);
  }
  return result;
}

long double s21_sqrt(double x) {
  long double result = 0.0;
  if (s21_isnan(x) || (x < 0))
    result = S21_NAN;
  else if (s21_isinf(x))
    result = S21_INF;
  else {
    long double left = 0;
    long double right = (x > 1) ? x : 1;
    long double middle = (right + left) / 2;
    while ((middle - left) > S21_EPSILON) {
      if (middle * middle > x) {
        right = middle;
      } else {
        left = middle;
      }
      middle = (right + left) / 2;
    }
    result = middle;
  }
  return result;
}

long double s21_atan(double x) {
  long double result = 0.0;
  if (s21_isnan(x)) {
    result = S21_NAN;

  } else if (s21_isinf(x)) {
    result = (x > 0) ? (S21_PI / 2) : (-S21_PI / 2);

  } else if (s21_fabs(x) == 1) {
    result = (x > 0) ? (S21_PI / 4) : (-S21_PI / 4);

  } else if (s21_fabs(x) > 1) {
    int sign = (x < 0) ? -1 : 1;
    x = 1.0 / s21_fabs(x);
    result = sign * (S21_PI / 2 - s21_atan(x));
  } else {
    double term = x;
    double divisor = 1.0;
    for (int n = 1; n <= 1000000; ++n) {
      result += term / divisor;
      term *= -x * x;
      divisor += 2.0;
    }
  }

  return result;
}

long double s21_asin(double x) {
  long double result = 0.0;
  if (s21_isnan(x) || s21_fabs(x) > 1) {
    result = S21_NAN;
  } else {
    result = s21_atan(x / s21_sqrt(1 - x * x));
  }
  return result;
}

long double s21_acos(double x) {
  long double result = 0.0;
  if (s21_isnan(x) || s21_fabs(x) > 1) {
    result = S21_NAN;
  } else {
    result = S21_PI / 2 - s21_atan(x / s21_sqrt(1 - x * x));
  }
  return result;
}