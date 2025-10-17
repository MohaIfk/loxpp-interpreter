#pragma once
#include <variant>
#include <cmath>
#include <stdexcept>
#include <limits>
#include <string>

#ifdef NUMBER_USE_INT64_VARIANT
class Number {
  std::variant<int64_t, double> value;
public:
  explicit Number(const int64_t number) : value(number) {}
  explicit Number(const size_t number) : value(static_cast<int64_t>(number)) {}
  explicit Number(const int number) : value(static_cast<int64_t>(number)) {}
  explicit Number(const double number) : value(number) {}

  bool isInteger() const { return std::holds_alternative<int64_t>(value); }

  // Check if the value has no fractional part
  bool hasNoFraction() const {
    if (isInteger()) return true;
    const double d = std::get<double>(value);
    return std::floor(d) == d && !std::isinf(d) && !std::isnan(d);
  }

  bool tryGetInteger(int64_t& number) const {
    if (isInteger()) {
      number = std::get<int64_t>(value);
      return true;
    }

    double d = std::get<double>(value);
    if (hasNoFraction() &&
      d >= static_cast<double>(std::numeric_limits<int64_t>::min()) &&
      d <= static_cast<double>(std::numeric_limits<int64_t>::max())) {
      number = static_cast<int64_t>(d);
      return true;
    }
    return false;
  }

  double asDouble() const {
    return std::visit(
      []<typename T>(T&& arg) -> double {
        using Arg = std::decay_t<T>;
        if constexpr (std::is_same_v<Arg, int64_t>) {
          return static_cast<double>(arg);
        } else {
          return arg;
        }
      },
      value
    );
  }

  void optimizeStorage() {
    if (!isInteger()) {
      if (int64_t intVal; tryGetInteger(intVal)) {
        value = intVal;
      }
    }
  }

  Number operator+(const Number &other) const {
    if (isInteger() && other.isInteger()) {
      int64_t a = std::get<int64_t>(value);
      int64_t b = std::get<int64_t>(other.value);

      if ((b > 0 && a <= std::numeric_limits<int64_t>::max() - b) ||
        (b < 0 && a >= std::numeric_limits<int64_t>::min() - b)) {
        return Number(a + b);
      }
    }

    const double result = asDouble() + other.asDouble();
    Number num(result);
    num.optimizeStorage();
    return num;
  }
  Number operator-(const Number &other) const {
    if (isInteger() && other.isInteger()) {
      int64_t a = std::get<int64_t>(value);
      int64_t b = std::get<int64_t>(other.value);

      if ((b > 0 && a >= std::numeric_limits<int64_t>::min() + b) ||
        (b < 0 && a <= std::numeric_limits<int64_t>::max() + b)) {
        return Number(a - b);
      }
    }

    Number num(asDouble() - other.asDouble());
    num.optimizeStorage();
    return num;
  }
  Number operator*(const Number &other) const {
    if (isInteger() && other.isInteger()) {
      int64_t a = std::get<int64_t>(value);
      int64_t b = std::get<int64_t>(other.value);

      if (a == 0 || b == 0) return Number(0);

      if (a > 0) {
        if (b > 0) {
          if (a <= std::numeric_limits<int64_t>::max() / b) {
            return Number(a * b);
          }
        } else { // b < 0
          if (b >= std::numeric_limits<int64_t>::min() / a) {
            return Number(a * b);
          }
        }
      } else { // a < 0
        if (b > 0) {
          if (a >= std::numeric_limits<int64_t>::min() / b) {
            return Number(a * b);
          }
        } else {
          if (a >= std::numeric_limits<int64_t>::max() / b) {
            return Number(a * b);
          }
        }
      }
    }

    Number num(asDouble() * other.asDouble());
    num.optimizeStorage();
    return num;
  }
  Number operator/(const Number &other) const {
    if (isInteger() && other.isInteger()) {
      const int64_t a = std::get<int64_t>(value);
      const int64_t b = std::get<int64_t>(other.value);

      if (b != 0 && a % b == 0) {
        return Number(a / b);
      }
    }

    Number num(asDouble() / other.asDouble());
    num.optimizeStorage();
    return num;
  }
  Number operator%(const Number &other) const;
  Number operator-() const {
    if (isInteger()) {
      if (const int64_t val = std::get<int64_t>(value); val != std::numeric_limits<int64_t>::min()) {
        return Number(-val);
      }
    }
    Number num(-asDouble());
    num.optimizeStorage();
    return num;
  }
  Number operator+() const {
    if (isInteger()) {
      if (const int64_t val = std::get<int64_t>(value); val != std::numeric_limits<int64_t>::max()) {
        return Number(+val);
      }
    }
    Number num(+asDouble());
    num.optimizeStorage();
    return num;
  }
  Number operator++(int) const {
    return operator+(Number{1});
  }
  Number operator--(int) const {
    return operator-(Number(1));
  };
  Number operator&(const Number &other) const;
  Number operator^(const Number &other) const;
  Number operator~() const;
  Number operator!() const;

  bool operator==(const Number &other) const {
    return asDouble() == other.asDouble();
  }
  bool operator!=(const Number &other) const {
    return asDouble() != other.asDouble();
  }
  bool operator<(const Number &other) const {
    return asDouble() < other.asDouble();
  }
  bool operator<=(const Number &other) const {
    return asDouble() <= other.asDouble();
  }
  bool operator>(const Number &other) const {
    return asDouble() > other.asDouble();
  }
  bool operator>=(const Number &other) const {
    return asDouble() >= other.asDouble();
  }

  bool canBeExactInt64() const {
    int64_t dummy;
    return tryGetInteger(dummy);
  }

  int64_t asInt64() const {
    if (int64_t result; tryGetInteger(result)) {
      return result;
    }
    throw std::runtime_error("Number cannot be represented as int64_t");
  }

  std::string asString() const {
    std::ostringstream oss;
    if (isInteger()) {
      oss << std::get<int64_t>(value);
    } else {
      oss << std::get<double>(value);
    }
    return oss.str();
  }
};
#else
class Number {
  double value;
public:
  explicit Number(const int64_t number) : value(static_cast<double>(number)) {}
  explicit Number(const size_t number) : value(static_cast<double>(number)) {}
  explicit Number(const int number) : value(static_cast<double>(number)) {}
  explicit Number(const double number) : value(number) {}

  constexpr bool isInteger() const { return false; }

  constexpr bool hasNoFraction() const { return false; }

  constexpr bool tryGetInteger(int64_t& number) const { return false; }

  double asDouble() const {
    return value;
  }

  void optimizeStorage() {}

  Number operator+(const Number &other) const {
    return Number(value + other.value);
  }
  Number operator-(const Number &other) const {
    return Number(value - other.value);
  }

  Number operator*(const Number &other) const {
    return Number(value * other.value);
  }
  Number operator/(const Number &other) const {
    return Number(value / other.value);
  }
  Number operator-() const {
    return Number(-value);
  }
  Number operator+() const {
    return Number(+value);
  }
  Number operator++(int) const {
    return Number(value + 1);
  }
  Number operator--(int) const {
    return Number(value - 1);
  }

  bool operator==(const Number &other) const {
    return value == other.value;
  }
  bool operator!=(const Number &other) const {
    return value != other.value;
  }
  bool operator<(const Number &other) const {
    return value < other.value;
  }
  bool operator<=(const Number &other) const {
    return value <= other.value;
  }
  bool operator>(const Number &other) const {
    return value > other.value;
  }
  bool operator>=(const Number &other) const {
    return value >= other.value;
  }

  constexpr bool canBeExactInt64() const { return false; }

  int64_t asInt64() const {
    throw std::runtime_error("Number cannot be represented as int64_t");
  }

  std::string asString() const {
    std::ostringstream oss;
    oss << value;
    return oss.str();
  }
};
#endif