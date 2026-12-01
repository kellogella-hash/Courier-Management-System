// Minimal self-contained unit test framework (no external dependencies).
//
// Usage:
//   TEST_CASE(something_works) { CHECK(1 + 1 == 2); }
//   TEST_MAIN
//
// Each test file becomes one executable; CTest runs them all.
#pragma once

#include <cmath>
#include <functional>
#include <iostream>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace testfw {

struct TestCase {
  std::string name;
  std::function<void()> body;
};

struct Failure {
  std::string message;
};

inline std::vector<TestCase>& registry() {
  static std::vector<TestCase> tests;
  return tests;
}

struct Registrar {
  Registrar(std::string name, std::function<void()> body) {
    registry().push_back({std::move(name), std::move(body)});
  }
};

inline std::string location(const char* file, int line) {
  return std::string(file) + ":" + std::to_string(line) + ": ";
}

inline int runAll() {
  int failed = 0;
  for (const auto& test : registry()) {
    try {
      test.body();
      std::cout << "[ PASS ] " << test.name << '\n';
    } catch (const Failure& f) {
      ++failed;
      std::cout << "[ FAIL ] " << test.name << "\n         " << f.message << '\n';
    } catch (const std::exception& e) {
      ++failed;
      std::cout << "[ FAIL ] " << test.name << "\n         unexpected exception: " << e.what() << '\n';
    }
  }
  std::cout << (registry().size() - static_cast<std::size_t>(failed)) << " of " << registry().size()
            << " tests passed\n";
  return failed == 0 ? 0 : 1;
}

}  // namespace testfw

#define TEST_CASE(name)                                         \
  static void name();                                           \
  static const testfw::Registrar name##_registrar(#name, name); \
  static void name()

#define CHECK(condition)                                                                   \
  do {                                                                                     \
    if (!(condition))                                                                      \
      throw testfw::Failure{testfw::location(__FILE__, __LINE__) + "CHECK(" #condition ")"}; \
  } while (0)

#define CHECK_EQ(actual, expected)                                                    \
  do {                                                                                \
    const auto& actual_value_ = (actual);                                             \
    const auto& expected_value_ = (expected);                                         \
    if (!(actual_value_ == expected_value_)) {                                        \
      std::ostringstream msg_;                                                        \
      msg_ << testfw::location(__FILE__, __LINE__) << "CHECK_EQ(" #actual ", " #expected \
           << ") got '" << actual_value_ << "', expected '" << expected_value_ << "'";  \
      throw testfw::Failure{msg_.str()};                                              \
    }                                                                                 \
  } while (0)

#define CHECK_NEAR(actual, expected, tolerance)                                          \
  do {                                                                                   \
    const double actual_value_ = (actual);                                               \
    const double expected_value_ = (expected);                                           \
    if (std::fabs(actual_value_ - expected_value_) > (tolerance)) {                      \
      std::ostringstream msg_;                                                           \
      msg_ << testfw::location(__FILE__, __LINE__) << "CHECK_NEAR(" #actual ") got "      \
           << actual_value_ << ", expected " << expected_value_;                         \
      throw testfw::Failure{msg_.str()};                                                 \
    }                                                                                    \
  } while (0)

#define CHECK_THROWS_AS(expression, ExceptionType)                                       \
  do {                                                                                   \
    bool caught_expected_ = false;                                                       \
    try {                                                                                \
      expression;                                                                        \
    } catch (const ExceptionType&) {                                                     \
      caught_expected_ = true;                                                           \
    } catch (...) {                                                                      \
    }                                                                                    \
    if (!caught_expected_)                                                               \
      throw testfw::Failure{testfw::location(__FILE__, __LINE__) +                       \
                            "expected " #ExceptionType " from: " #expression};           \
  } while (0)

#define TEST_MAIN \
  int main() { return testfw::runAll(); }
