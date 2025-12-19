# C++ 핵심 문법 복습

## 📋 개요

엔진 개발에 필요한 C++ 핵심 문법을 복습합니다.
"안다고 생각하지만 확실히 알아야 하는" 내용들입니다.

---

## 1. 포인터와 참조

### 1.1 포인터 (Pointer)

포인터는 **메모리 주소**를 저장하는 변수입니다.

```cpp
int value = 42;
int* ptr = &value;  // ptr은 value의 주소를 저장

// 역참조 (주소가 가리키는 값에 접근)
int x = *ptr;       // x = 42
*ptr = 100;         // value가 100으로 변경됨
```

**메모리 시각화**:
```
주소        값         변수명
0x1000     42    ←    value
0x1008     0x1000 ←   ptr (value의 주소를 저장)
```

### 1.2 nullptr

C++11부터 `NULL` 대신 `nullptr` 사용:

```cpp
// 나쁜 예 (구식)
int* ptr = NULL;      // 0으로 정의됨, 타입 안전성 문제

// 좋은 예 (현대 C++)
int* ptr = nullptr;   // 타입 안전한 널 포인터
```

### 1.3 참조 (Reference)

참조는 **별명(alias)**입니다. 이미 존재하는 변수의 다른 이름.

```cpp
int value = 42;
int& ref = value;   // ref는 value의 별명

ref = 100;          // value도 100이 됨
```

### 1.4 포인터 vs 참조

| 특성 | 포인터 | 참조 |
|------|--------|------|
| 초기화 | 나중에 가능 | 선언 시 필수 |
| 재할당 | 다른 주소 가리킬 수 있음 | 불가능 |
| null | nullptr 가능 | null 불가 |
| 문법 | `*`, `&`, `->` 필요 | 일반 변수처럼 사용 |
| 용도 | 동적 할당, 선택적 값 | 함수 파라미터, 별명 |

### 1.5 const 포인터와 참조

```cpp
// 가리키는 값이 const
const int* ptr1 = &value;   // *ptr1 = 10; 불가
int const* ptr2 = &value;   // 위와 동일

// 포인터 자체가 const
int* const ptr3 = &value;   // ptr3 = &other; 불가

// 둘 다 const
const int* const ptr4 = &value;

// const 참조 (가장 많이 사용)
const int& ref = value;     // ref로 수정 불가
```

**팁**: `const`는 왼쪽에 있는 것을 수식합니다 (맨 앞 제외).

---

## 2. 클래스와 구조체

### 2.1 struct vs class

C++에서 유일한 차이는 **기본 접근 지정자**:

```cpp
struct MyStruct {
    int x;      // public (기본)
};

class MyClass {
    int x;      // private (기본)
};
```

**관례**:
- `struct`: 데이터만 담는 단순한 타입 (POD)
- `class`: 동작(메서드)이 있는 타입

### 2.2 생성자와 소멸자

```cpp
class Engine {
public:
    // 기본 생성자
    Engine() {
        std::cout << "Engine 생성\n";
    }
    
    // 매개변수 생성자
    Engine(const std::string& name) : m_name(name) {
        std::cout << m_name << " 생성\n";
    }
    
    // 소멸자
    ~Engine() {
        std::cout << m_name << " 파괴\n";
    }

private:
    std::string m_name;
};
```

### 2.3 멤버 초기화 리스트

생성자 본문보다 **초기화 리스트**가 더 효율적:

```cpp
class Renderer {
public:
    // 나쁜 예: 먼저 기본 생성 후 대입
    Renderer(int width, int height) {
        m_width = width;    // 대입
        m_height = height;
    }
    
    // 좋은 예: 직접 초기화
    Renderer(int width, int height)
        : m_width(width)    // 초기화
        , m_height(height)
    {
    }

private:
    int m_width;
    int m_height;
};
```

### 2.4 복사 생성자와 대입 연산자

```cpp
class Buffer {
public:
    Buffer(const Buffer& other);             // 복사 생성자
    Buffer& operator=(const Buffer& other);  // 복사 대입 연산자
    
    Buffer(Buffer&& other) noexcept;              // 이동 생성자
    Buffer& operator=(Buffer&& other) noexcept;   // 이동 대입 연산자
};
```

### 2.5 Rule of Five/Zero

**Rule of Five**: 다음 중 하나라도 정의하면 나머지도 모두 정의해야 함:
1. 소멸자
2. 복사 생성자
3. 복사 대입 연산자
4. 이동 생성자
5. 이동 대입 연산자

**Rule of Zero**: 리소스를 직접 관리하지 말고 스마트 포인터 사용.
그러면 컴파일러가 자동 생성하는 것으로 충분.

---

## 3. 동적 메모리

### 3.1 new와 delete

```cpp
// 단일 객체
int* ptr = new int(42);
delete ptr;

// 배열
int* arr = new int[100];
delete[] arr;  // 배열은 delete[] 사용!
```

**주의**: `new`와 `delete`를 직접 사용하는 것은 현대 C++에서 권장하지 않음!

### 3.2 문제점

```cpp
void problematic() {
    int* ptr = new int(42);
    
    if (someCondition) {
        return;  // 메모리 누수!
    }
    
    delete ptr;
}
```

**해결책**: 스마트 포인터 (다음 문서에서 다룸)

---

## 4. 상속과 다형성

### 4.1 기본 상속

```cpp
class GameObject {
public:
    virtual void Update(float deltaTime) {
        // 기본 구현
    }
    
    virtual ~GameObject() = default;  // 가상 소멸자 필수!
    
protected:
    std::string m_name;
};

class Player : public GameObject {
public:
    void Update(float deltaTime) override {
        // Player만의 구현
        GameObject::Update(deltaTime);  // 부모 호출 가능
    }
};
```

### 4.2 virtual, override, final

```cpp
class Base {
public:
    virtual void foo();          // 가상 함수
    virtual void bar() = 0;      // 순수 가상 함수 (추상)
};

class Derived : public Base {
public:
    void foo() override;         // 오버라이드 명시
    void bar() override final;   // 이 이후로 오버라이드 불가
};
```

### 4.3 왜 가상 소멸자가 필요한가?

```cpp
class Base {
public:
    ~Base() { std::cout << "Base 소멸\n"; }
};

class Derived : public Base {
public:
    ~Derived() { std::cout << "Derived 소멸\n"; }
};

Base* ptr = new Derived();
delete ptr;  // "Base 소멸"만 출력! Derived 소멸자 안 불림!
```

**해결**:
```cpp
class Base {
public:
    virtual ~Base() { std::cout << "Base 소멸\n"; }
};
// 이제 "Derived 소멸" → "Base 소멸" 순서로 출력
```

---

## 5. 템플릿 기초

### 5.1 함수 템플릿

```cpp
template<typename T>
T Max(T a, T b) {
    return (a > b) ? a : b;
}

// 사용
int maxInt = Max(10, 20);           // T = int
float maxFloat = Max(1.5f, 2.5f);   // T = float
```

### 5.2 클래스 템플릿

```cpp
template<typename T>
class Array {
public:
    Array(size_t size) : m_size(size) {
        m_data = new T[size];
    }
    
    ~Array() {
        delete[] m_data;
    }
    
    T& operator[](size_t index) {
        return m_data[index];
    }

private:
    T* m_data;
    size_t m_size;
};

// 사용
Array<int> intArray(10);
Array<float> floatArray(20);
```

### 5.3 템플릿 특수화

```cpp
// 일반 템플릿
template<typename T>
void Print(T value) {
    std::cout << value << '\n';
}

// bool에 대한 특수화
template<>
void Print<bool>(bool value) {
    std::cout << (value ? "true" : "false") << '\n';
}
```

---

## 6. 네임스페이스

### 6.1 기본 사용

```cpp
namespace Engine {
    class Renderer { };
    
    namespace Graphics {
        class Shader { };
    }
}

// 사용
Engine::Renderer renderer;
Engine::Graphics::Shader shader;
```

### 6.2 using 지시문

```cpp
// 특정 이름만
using Engine::Renderer;
Renderer renderer;

// 네임스페이스 전체 (주의해서 사용)
using namespace Engine;

// 절대 하지 말 것: 헤더에서 using namespace!
```

### 6.3 익명 네임스페이스

```cpp
// 이 파일에서만 접근 가능 (internal linkage)
namespace {
    int privateVariable = 42;
    void privateFunction() { }
}

// C 스타일 static과 동일한 효과
static int alsoPrivate = 42;
```

---

## 7. 타입 캐스팅

### 7.1 C++ 스타일 캐스트

```cpp
// static_cast: 일반적인 형 변환
float f = 3.14f;
int i = static_cast<int>(f);

// dynamic_cast: 상속 관계에서 안전한 다운캐스트
Base* basePtr = new Derived();
Derived* derivedPtr = dynamic_cast<Derived*>(basePtr);
if (derivedPtr) {
    // 성공
}

// const_cast: const 제거 (주의!)
const int* cptr = &value;
int* ptr = const_cast<int*>(cptr);

// reinterpret_cast: 비트 단위 재해석 (위험!)
void* voidPtr = reinterpret_cast<void*>(intPtr);
```

### 7.2 언제 무엇을 사용하는가?

| 캐스트 | 용도 | 안전성 |
|--------|------|--------|
| static_cast | 숫자 변환, 업캐스트 | 보통 |
| dynamic_cast | 다운캐스트 (RTTI) | 안전 |
| const_cast | const 제거 | 주의 |
| reinterpret_cast | 메모리 재해석 | 위험 |

---

## 8. 전처리기

### 8.1 매크로

```cpp
// 상수 정의 (가능하면 constexpr 사용)
#define MAX_SIZE 1024

// 조건부 컴파일
#ifdef _DEBUG
    #define LOG(msg) std::cout << msg << '\n'
#else
    #define LOG(msg)
#endif

// 인클루드 가드
#ifndef ENGINE_RENDERER_H
#define ENGINE_RENDERER_H
// ...
#endif

// 또는 (대부분의 컴파일러 지원)
#pragma once
```

### 8.2 현대 C++ 대안

```cpp
// 매크로 상수 대신
constexpr int MaxSize = 1024;

// 매크로 함수 대신
template<typename T>
constexpr T Max(T a, T b) {
    return (a > b) ? a : b;
}

// 조건부 컴파일 대신 (가능한 경우)
if constexpr (IsDebugBuild) {
    // ...
}
```

---

## ✅ 체크리스트

- [ ] 포인터와 참조의 차이 설명 가능
- [ ] const 포인터 읽는 법 이해
- [ ] 초기화 리스트를 사용해야 하는 이유 이해
- [ ] Rule of Five/Zero 설명 가능
- [ ] 가상 소멸자가 필요한 이유 이해
- [ ] 템플릿 기본 문법 이해
- [ ] C++ 캐스트 4종류 구분 가능

---

## 🔗 다음 문서

[스마트 포인터와 RAII](02-smart-pointers-raii.md)로 이동하세요.
