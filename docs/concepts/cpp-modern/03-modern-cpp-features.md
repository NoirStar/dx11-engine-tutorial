# 현대 C++ 기능 (C++11/14/17/20)

## 📋 개요

엔진 개발에 활용할 현대 C++ 기능들을 배웁니다.
C++11부터 C++20까지 핵심 기능을 다룹니다.

---

## 1. auto 키워드

### 1.1 기본 사용

```cpp
// 컴파일러가 타입 추론
auto x = 42;              // int
auto y = 3.14;            // double
auto z = "hello";         // const char*
auto s = std::string();   // std::string

// 이터레이터에서 유용
std::vector<std::pair<int, std::string>> data;
for (auto it = data.begin(); it != data.end(); ++it) {
    // ...
}

// const와 참조
const auto& ref = someValue;
auto&& universal = getValue();  // 유니버설 참조
```

### 1.2 언제 auto를 사용하는가?

```cpp
// ✅ 좋은 경우: 타입이 명백하거나 길 때
auto ptr = std::make_unique<Widget>();
auto it = container.begin();
auto result = static_cast<float>(value);

// ⚠️ 주의: 타입이 명확하지 않을 때
auto config = getConfig();  // 무슨 타입인지 알기 어려움
Config config = getConfig();  // 더 명확
```

### 1.3 함수 반환 타입 추론 (C++14)

```cpp
auto add(int a, int b) {
    return a + b;  // 반환 타입 자동 추론 (int)
}

// trailing return type
auto divide(int a, int b) -> double {
    return static_cast<double>(a) / b;
}
```

---

## 2. 범위 기반 for 루프

### 2.1 기본 사용

```cpp
std::vector<int> numbers = {1, 2, 3, 4, 5};

// 복사본으로 순회 (수정 안 함)
for (int n : numbers) {
    std::cout << n << ' ';
}

// 참조로 순회 (수정 가능)
for (int& n : numbers) {
    n *= 2;
}

// const 참조 (읽기만, 복사 없음) - 가장 일반적
for (const auto& n : numbers) {
    std::cout << n << ' ';
}
```

### 2.2 초기화와 함께 (C++20)

```cpp
for (auto vec = getVector(); const auto& item : vec) {
    // vec을 한 번만 평가
}
```

---

## 3. 람다 표현식

### 3.1 기본 문법

```cpp
// [캡처](매개변수) -> 반환타입 { 본문 }
auto add = [](int a, int b) -> int {
    return a + b;
};

int result = add(3, 4);  // 7
```

### 3.2 캡처

```cpp
int x = 10;
int y = 20;

// 값으로 캡처 (복사본)
auto f1 = [x]() { return x; };

// 참조로 캡처
auto f2 = [&x]() { x = 100; };  // 원본 수정

// 모든 변수 값으로
auto f3 = [=]() { return x + y; };

// 모든 변수 참조로
auto f4 = [&]() { x = y = 0; };

// 혼합
auto f5 = [&x, y]() { x = y; };  // x는 참조, y는 값

// 캡처 초기화 (C++14)
auto f6 = [z = x + y]() { return z; };
```

### 3.3 mutable

```cpp
int x = 10;

// 값 캡처된 변수는 기본적으로 수정 불가
auto f = [x]() mutable {
    x = 20;  // mutable이 있어야 가능
    return x;
};

// 원본 x는 여전히 10
```

### 3.4 제네릭 람다 (C++14/20)

```cpp
// C++14: auto 파라미터
auto print = [](const auto& value) {
    std::cout << value << '\n';
};

print(42);
print("hello");
print(3.14);

// C++20: 템플릿 람다
auto add = []<typename T>(T a, T b) {
    return a + b;
};
```

### 3.5 람다 활용 예시

```cpp
// STL 알고리즘과 함께
std::vector<int> nums = {3, 1, 4, 1, 5};

std::sort(nums.begin(), nums.end(), [](int a, int b) {
    return a > b;  // 내림차순
});

auto it = std::find_if(nums.begin(), nums.end(), [](int n) {
    return n > 3;
});

// 콜백 함수로
void processAsync(std::function<void(int)> callback) {
    // ...
    callback(result);
}

processAsync([](int result) {
    std::cout << "완료: " << result << '\n';
});
```

---

## 4. constexpr

### 4.1 컴파일 타임 상수

```cpp
// C++11: 단순 표현식
constexpr int Size = 100;
constexpr double Pi = 3.14159265359;

// 배열 크기로 사용 가능
int array[Size];
```

### 4.2 constexpr 함수

```cpp
// C++11: 단일 return문만
constexpr int square11(int x) {
    return x * x;
}

// C++14+: 복잡한 로직 가능
constexpr int factorial(int n) {
    int result = 1;
    for (int i = 2; i <= n; ++i) {
        result *= i;
    }
    return result;
}

// 컴파일 타임에 계산됨
constexpr int fact5 = factorial(5);  // 120
static_assert(fact5 == 120);
```

### 4.3 if constexpr (C++17)

```cpp
template<typename T>
void process(T value) {
    if constexpr (std::is_integral_v<T>) {
        // 정수 타입일 때만 컴파일됨
        std::cout << "정수: " << value << '\n';
    } else if constexpr (std::is_floating_point_v<T>) {
        // 부동소수점일 때만 컴파일됨
        std::cout << "실수: " << value << '\n';
    } else {
        // 그 외
        std::cout << "기타\n";
    }
}
```

---

## 5. 초기화 개선

### 5.1 균일 초기화 (Uniform Initialization)

```cpp
// 모든 것을 {} 로 초기화
int x{42};
std::vector<int> v{1, 2, 3, 4, 5};
std::map<std::string, int> m{{"one", 1}, {"two", 2}};

// 축소 변환 방지
int y = 3.14;   // OK (3으로 절삭)
int z{3.14};    // 컴파일 에러! 축소 변환 감지
```

### 5.2 멤버 초기화

```cpp
class Widget {
public:
    Widget() = default;
    Widget(int value) : m_value(value) {}

private:
    int m_value = 0;          // 클래스 내 초기화
    std::string m_name = "";
    std::vector<int> m_data{1, 2, 3};
};
```

### 5.3 지정 초기화 (C++20)

```cpp
struct Config {
    int width = 800;
    int height = 600;
    bool fullscreen = false;
    std::string title = "App";
};

// 원하는 멤버만 지정
Config config{
    .width = 1920,
    .height = 1080,
    .fullscreen = true
    // title은 기본값 사용
};
```

---

## 6. enum class

### 6.1 기존 enum의 문제

```cpp
// 기존 enum (C 스타일)
enum Color { Red, Green, Blue };
enum TrafficLight { Red, Yellow, Green };  // 에러! Red 중복

int x = Red;  // 암시적 int 변환
```

### 6.2 enum class 사용

```cpp
// 스코프가 있는 enum
enum class Color { Red, Green, Blue };
enum class TrafficLight { Red, Yellow, Green };  // OK! 각자 스코프

Color c = Color::Red;
TrafficLight t = TrafficLight::Red;  // 다른 타입

// 암시적 변환 불가
// int x = Color::Red;  // 에러!
int x = static_cast<int>(Color::Red);  // 명시적 변환 필요
```

### 6.3 기본 타입 지정

```cpp
enum class Result : uint8_t {
    Success = 0,
    Failure = 1,
    Pending = 2
};

// 메모리 효율적
static_assert(sizeof(Result) == 1);
```

---

## 7. 구조적 바인딩 (C++17)

### 7.1 기본 사용

```cpp
// pair
std::pair<int, std::string> p{42, "hello"};
auto [num, str] = p;  // num = 42, str = "hello"

// tuple
std::tuple<int, float, std::string> t{1, 2.5f, "test"};
auto [a, b, c] = t;

// 배열
int arr[] = {1, 2, 3};
auto [x, y, z] = arr;

// 구조체
struct Point { int x, y; };
Point pt{10, 20};
auto [px, py] = pt;
```

### 7.2 활용 예시

```cpp
// map 순회
std::map<std::string, int> ages = {{"Alice", 30}, {"Bob", 25}};

for (const auto& [name, age] : ages) {
    std::cout << name << ": " << age << '\n';
}

// 함수 다중 반환값
auto getMinMax(const std::vector<int>& v) {
    auto [minIt, maxIt] = std::minmax_element(v.begin(), v.end());
    return std::pair{*minIt, *maxIt};
}

auto [min, max] = getMinMax(numbers);
```

---

## 8. std::optional (C++17)

### 8.1 선택적 값 표현

```cpp
#include <optional>

std::optional<int> findValue(const std::vector<int>& v, int target) {
    auto it = std::find(v.begin(), v.end(), target);
    if (it != v.end()) {
        return *it;
    }
    return std::nullopt;  // 값 없음
}

// 사용
if (auto result = findValue(vec, 42)) {
    std::cout << "찾음: " << *result << '\n';
} else {
    std::cout << "못 찾음\n";
}

// 또는
auto result = findValue(vec, 42);
int value = result.value_or(-1);  // 없으면 -1
```

### 8.2 optional 멤버 함수

```cpp
std::optional<Widget> opt;

opt.has_value();  // 값이 있는지
*opt;             // 값 접근 (체크 필요)
opt.value();      // 값 접근 (없으면 예외)
opt.value_or(defaultValue);  // 없으면 기본값
opt.reset();      // 값 제거
opt.emplace(args...);  // 값 생성
```

---

## 9. std::variant (C++17)

### 9.1 타입 안전한 union

```cpp
#include <variant>

std::variant<int, float, std::string> v;

v = 42;           // int
v = 3.14f;        // float
v = "hello";      // string

// 현재 타입 확인
if (std::holds_alternative<int>(v)) {
    int value = std::get<int>(v);
}

// 안전한 접근
if (auto* ptr = std::get_if<int>(&v)) {
    std::cout << *ptr << '\n';
}
```

### 9.2 std::visit

```cpp
std::variant<int, float, std::string> v = 42;

std::visit([](auto&& arg) {
    std::cout << arg << '\n';
}, v);

// 타입별 다른 처리
std::visit([](auto&& arg) {
    using T = std::decay_t<decltype(arg)>;
    if constexpr (std::is_same_v<T, int>) {
        std::cout << "정수: " << arg << '\n';
    } else if constexpr (std::is_same_v<T, float>) {
        std::cout << "실수: " << arg << '\n';
    } else {
        std::cout << "문자열: " << arg << '\n';
    }
}, v);
```

---

## 10. std::span (C++20)

### 10.1 비소유 뷰

```cpp
#include <span>

void processData(std::span<int> data) {
    for (int& x : data) {
        x *= 2;
    }
}

// 다양한 컨테이너에서 사용 가능
std::vector<int> vec = {1, 2, 3, 4, 5};
processData(vec);

std::array<int, 3> arr = {10, 20, 30};
processData(arr);

int cArr[] = {100, 200};
processData(cArr);

// 부분 범위
processData(std::span{vec}.subspan(1, 3));  // 2, 3, 4만
```

---

## 11. Concepts (C++20)

### 11.1 템플릿 제약 조건

```cpp
#include <concepts>

// 개념 정의
template<typename T>
concept Numeric = std::is_arithmetic_v<T>;

// 개념 사용
template<Numeric T>
T add(T a, T b) {
    return a + b;
}

// 또는 requires 절 사용
template<typename T>
requires Numeric<T>
T multiply(T a, T b) {
    return a * b;
}

// 간단한 형태
auto divide(Numeric auto a, Numeric auto b) {
    return a / b;
}
```

### 11.2 표준 Concepts

```cpp
#include <concepts>

template<std::integral T>      // 정수 타입만
void intOnly(T value);

template<std::floating_point T>  // 부동소수점만
void floatOnly(T value);

template<std::copyable T>      // 복사 가능한 타입만
void needsCopy(T value);

template<std::invocable<int> F>  // int를 받아 호출 가능한 것만
void callback(F func);
```

---

## 12. std::format (C++20)

### 12.1 안전한 문자열 포맷팅

```cpp
#include <format>

std::string s = std::format("Hello, {}!", "World");
std::string n = std::format("Value: {}", 42);
std::string f = std::format("Pi: {:.2f}", 3.14159);  // "Pi: 3.14"

// 위치 지정
std::string p = std::format("{1} {0}", "World", "Hello");  // "Hello World"

// 정렬
std::format("{:>10}", 42);   // "        42" (오른쪽)
std::format("{:<10}", 42);   // "42        " (왼쪽)
std::format("{:^10}", 42);   // "    42    " (가운데)

// 진법
std::format("{:x}", 255);    // "ff" (16진수)
std::format("{:b}", 10);     // "1010" (2진수)
std::format("{:o}", 8);      // "10" (8진수)
```

### 12.2 사용자 정의 타입

```cpp
struct Point { int x, y; };

template<>
struct std::formatter<Point> {
    constexpr auto parse(std::format_parse_context& ctx) {
        return ctx.begin();
    }
    
    auto format(const Point& p, std::format_context& ctx) const {
        return std::format_to(ctx.out(), "({}, {})", p.x, p.y);
    }
};

Point p{10, 20};
std::format("Point: {}", p);  // "Point: (10, 20)"
```

---

## ✅ 체크리스트

- [ ] auto 사용 시 주의점 이해
- [ ] 람다 캡처 종류 (값, 참조, 혼합) 이해
- [ ] constexpr과 if constexpr 차이 이해
- [ ] enum class 사용 이유 이해
- [ ] 구조적 바인딩 문법 숙지
- [ ] optional, variant, span 용도 이해
- [ ] Concepts 기본 개념 이해
- [ ] std::format 기본 사용법 숙지

---

## 🔗 다음 문서

[그래픽스 수학 기초](../graphics/01-math-basics.md)로 이동하세요.
