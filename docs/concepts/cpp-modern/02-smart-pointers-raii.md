# 스마트 포인터와 RAII

## 📋 개요

현대 C++에서 메모리 관리의 핵심인 스마트 포인터와 RAII 패턴을 배웁니다.
이것을 이해하면 메모리 누수 없는 안전한 코드를 작성할 수 있습니다.

---

## 1. RAII란?

### 1.1 Resource Acquisition Is Initialization

RAII는 C++의 핵심 idiom입니다:
- **리소스 획득**: 객체 생성자에서
- **리소스 해제**: 객체 소멸자에서

```cpp
class FileHandle {
public:
    FileHandle(const char* filename) {
        m_file = fopen(filename, "r");  // 생성자에서 획득
        if (!m_file) throw std::runtime_error("파일 열기 실패");
    }
    
    ~FileHandle() {
        if (m_file) fclose(m_file);     // 소멸자에서 해제
    }
    
    // 복사 금지 (Rule of Five)
    FileHandle(const FileHandle&) = delete;
    FileHandle& operator=(const FileHandle&) = delete;
    
private:
    FILE* m_file;
};

// 사용
void processFile() {
    FileHandle file("data.txt");  // 파일 열림
    // 작업...
    // 예외가 발생해도 소멸자가 호출되어 파일 닫힘!
}   // 스코프 끝 → 소멸자 호출 → 파일 닫힘
```

### 1.2 RAII의 장점

```cpp
// RAII 없이 (위험한 코드)
void dangerous() {
    int* data = new int[1000];
    
    if (condition1) {
        delete[] data;
        return;         // 여기서도 delete 필요
    }
    
    if (condition2) {
        throw Error();  // 메모리 누수! delete 안 됨
    }
    
    delete[] data;      // 여기까지 와야 delete
}

// RAII 사용 (안전한 코드)
void safe() {
    std::vector<int> data(1000);  // RAII로 관리
    
    if (condition1) {
        return;         // 자동 해제
    }
    
    if (condition2) {
        throw Error();  // 자동 해제
    }
}   // 자동 해제
```

### 1.3 RAII 적용 대상

| 리소스 | 획득 | 해제 | RAII 래퍼 |
|--------|------|------|-----------|
| 동적 메모리 | new | delete | std::unique_ptr |
| 파일 | fopen/CreateFile | fclose/CloseHandle | std::fstream / Custom |
| 뮤텍스 | lock | unlock | std::lock_guard |
| COM 객체 | Create* | Release | ComPtr |
| DirectX 리소스 | Create* | Release | ComPtr |

---

## 2. std::unique_ptr

### 2.1 독점 소유권

`unique_ptr`은 객체를 **혼자서만** 소유합니다.

```cpp
#include <memory>

// 생성
std::unique_ptr<int> ptr = std::make_unique<int>(42);

// 사용
std::cout << *ptr << '\n';    // 42

// 복사 불가!
// std::unique_ptr<int> copy = ptr;  // 컴파일 에러

// 이동은 가능
std::unique_ptr<int> moved = std::move(ptr);
// 이제 ptr은 nullptr
```

### 2.2 make_unique 사용

```cpp
// 나쁜 예: 예외 안전성 문제 가능
std::unique_ptr<Widget> w(new Widget(args));

// 좋은 예: 예외 안전, 더 효율적
auto w = std::make_unique<Widget>(args);
```

### 2.3 배열 지원

```cpp
// 배열 버전
auto arr = std::make_unique<int[]>(100);
arr[0] = 42;
```

### 2.4 커스텀 삭제자

```cpp
// DirectX 리소스 예시 (실제로는 ComPtr 사용)
auto deleter = [](ID3D11Buffer* buf) {
    if (buf) buf->Release();
};

std::unique_ptr<ID3D11Buffer, decltype(deleter)> buffer(rawPtr, deleter);
```

### 2.5 unique_ptr 멤버 함수

```cpp
std::unique_ptr<Widget> ptr = std::make_unique<Widget>();

ptr.get();      // 내부 포인터 반환 (소유권 유지)
ptr.reset();    // 현재 객체 삭제, nullptr로
ptr.reset(new Widget());  // 현재 삭제, 새 객체 소유
ptr.release();  // 소유권 포기, 내부 포인터 반환 (delete 필요!)

if (ptr) { }    // nullptr 체크
```

---

## 3. std::shared_ptr

### 3.1 공유 소유권

`shared_ptr`은 여러 곳에서 **함께 소유**할 수 있습니다.
내부적으로 참조 카운트를 관리합니다.

```cpp
#include <memory>

std::shared_ptr<Widget> ptr1 = std::make_shared<Widget>();
std::cout << ptr1.use_count() << '\n';  // 1

std::shared_ptr<Widget> ptr2 = ptr1;    // 복사 가능!
std::cout << ptr1.use_count() << '\n';  // 2

ptr1.reset();
std::cout << ptr2.use_count() << '\n';  // 1

// ptr2도 스코프 벗어나면 → 카운트 0 → 삭제
```

### 3.2 참조 카운트 시각화

```
ptr1 ──┐
       ├──→ [Control Block] ──→ [Widget]
ptr2 ──┘     (count: 2)

ptr1.reset() 후:

ptr2 ──────→ [Control Block] ──→ [Widget]
              (count: 1)

ptr2 스코프 벗어남:

             [Control Block] ──→ [Widget 삭제됨]
              (count: 0)
```

### 3.3 make_shared 사용

```cpp
// 나쁜 예: 메모리 할당 2번
std::shared_ptr<Widget> w(new Widget());

// 좋은 예: 메모리 할당 1번 (객체 + 컨트롤 블록 함께)
auto w = std::make_shared<Widget>();
```

### 3.4 shared_ptr 주의사항

```cpp
// 🚫 절대 하지 마세요: raw 포인터를 여러 shared_ptr에
Widget* raw = new Widget();
std::shared_ptr<Widget> sp1(raw);
std::shared_ptr<Widget> sp2(raw);  // 위험! 이중 삭제됨!

// ✅ 올바른 방법
auto sp1 = std::make_shared<Widget>();
std::shared_ptr<Widget> sp2 = sp1;  // 같은 컨트롤 블록 공유
```

---

## 4. std::weak_ptr

### 4.1 순환 참조 문제

```cpp
class Node {
public:
    std::shared_ptr<Node> next;
    std::shared_ptr<Node> prev;  // 문제!
};

auto node1 = std::make_shared<Node>();
auto node2 = std::make_shared<Node>();
node1->next = node2;
node2->prev = node1;
// 순환 참조! 둘 다 영원히 삭제 안 됨
```

```
node1 ──→ Node1 ──next──→ Node2 ←── node2
          ↑                 │
          └────prev─────────┘
          
참조 카운트가 절대 0이 되지 않음!
```

### 4.2 weak_ptr로 해결

```cpp
class Node {
public:
    std::shared_ptr<Node> next;
    std::weak_ptr<Node> prev;   // weak는 카운트 증가 안 함
};

auto node1 = std::make_shared<Node>();
auto node2 = std::make_shared<Node>();
node1->next = node2;
node2->prev = node1;  // weak_ptr은 순환 참조 안 만듦
```

### 4.3 weak_ptr 사용법

```cpp
std::shared_ptr<Widget> shared = std::make_shared<Widget>();
std::weak_ptr<Widget> weak = shared;

// weak_ptr은 직접 사용 불가, lock()으로 shared_ptr 얻기
if (std::shared_ptr<Widget> locked = weak.lock()) {
    // 객체가 아직 살아있음
    locked->doSomething();
} else {
    // 객체가 이미 삭제됨
}

// 또는 expired()로 확인
if (!weak.expired()) {
    // 살아있음 (하지만 직후 삭제될 수 있음!)
}
```

---

## 5. 스마트 포인터 선택 가이드

### 5.1 언제 무엇을 사용하는가?

```
소유권이 필요한가?
├── 예: 하나만 소유하는가?
│   ├── 예 → unique_ptr ⭐ (기본 선택)
│   └── 아니오: 공유 필요
│       └── shared_ptr
│           └── 순환 참조 위험 → weak_ptr
└── 아니오: 소유권 없이 참조만
    └── raw pointer 또는 참조
```

### 5.2 실전 예시: 엔진 코드

```cpp
class Engine {
public:
    // 엔진이 독점 소유하는 시스템들
    std::unique_ptr<Renderer> m_renderer;
    std::unique_ptr<AudioSystem> m_audio;
    std::unique_ptr<InputSystem> m_input;
};

class Scene {
public:
    // 여러 곳에서 참조되는 리소스
    std::shared_ptr<Mesh> m_sharedMesh;
    
    // 부모를 참조하지만 소유하진 않음
    std::weak_ptr<Scene> m_parent;
    
    // 자식은 소유
    std::vector<std::unique_ptr<GameObject>> m_children;
};

class Component {
public:
    // 소유하지 않는 참조 (GameObject가 Component를 소유)
    GameObject* m_owner;  // raw pointer OK (소유권 없음)
};
```

### 5.3 성능 고려

| 스마트 포인터 | 오버헤드 | 스레드 안전 |
|---------------|----------|-------------|
| unique_ptr | 거의 0 | 아니오 |
| shared_ptr | 컨트롤 블록 + 참조 카운트 | 참조 카운트만 |
| weak_ptr | shared_ptr과 동일 | 참조 카운트만 |

---

## 6. ComPtr (DirectX용)

### 6.1 COM과 참조 카운트

DirectX는 COM 기반이며, 자체 참조 카운트를 사용합니다.

```cpp
// 수동 관리 (위험)
ID3D11Device* device;
D3D11CreateDevice(..., &device);
// ... 사용 ...
device->Release();  // 반드시 해제!
```

### 6.2 ComPtr 사용

```cpp
#include <wrl/client.h>
using Microsoft::WRL::ComPtr;

ComPtr<ID3D11Device> device;
D3D11CreateDevice(..., device.GetAddressOf());
// 자동으로 Release() 호출됨
```

### 6.3 ComPtr 멤버 함수

```cpp
ComPtr<ID3D11Device> device;

device.Get();           // 내부 포인터 반환
device.GetAddressOf();  // 포인터의 주소 (&device.p)
device.ReleaseAndGetAddressOf();  // Release 후 주소 반환
device.Reset();         // Release 하고 nullptr로
device.As(&other);      // QueryInterface (인터페이스 변환)

if (device) { }         // nullptr 체크
```

### 6.4 일반적인 패턴

```cpp
// 생성
ComPtr<ID3D11Device> device;
ComPtr<ID3D11DeviceContext> context;
ComPtr<IDXGISwapChain> swapChain;

HRESULT hr = D3D11CreateDeviceAndSwapChain(
    nullptr,                    // 어댑터
    D3D_DRIVER_TYPE_HARDWARE,
    nullptr,                    // 소프트웨어
    createFlags,
    featureLevels,
    numFeatureLevels,
    D3D11_SDK_VERSION,
    &swapChainDesc,
    swapChain.GetAddressOf(),   // 출력
    device.GetAddressOf(),      // 출력
    nullptr,
    context.GetAddressOf()      // 출력
);

// 인터페이스 쿼리
ComPtr<IDXGIDevice> dxgiDevice;
device.As(&dxgiDevice);  // QueryInterface
```

---

## 7. 이동 시맨틱

### 7.1 복사 vs 이동

```cpp
std::vector<int> createVector() {
    std::vector<int> v(1000000);
    return v;  // 이동! (복사 아님)
}

std::vector<int> v = createVector();  // 효율적인 이동
```

### 7.2 std::move

```cpp
std::unique_ptr<Widget> ptr1 = std::make_unique<Widget>();

// std::move는 "이 객체를 이동해도 됩니다"라는 의도 표현
std::unique_ptr<Widget> ptr2 = std::move(ptr1);

// ptr1은 이제 nullptr (이동됨)
```

### 7.3 이동 생성자/대입 구현

```cpp
class Buffer {
public:
    Buffer(Buffer&& other) noexcept
        : m_data(other.m_data)
        , m_size(other.m_size)
    {
        // 원본을 유효하지만 빈 상태로
        other.m_data = nullptr;
        other.m_size = 0;
    }
    
    Buffer& operator=(Buffer&& other) noexcept {
        if (this != &other) {
            delete[] m_data;  // 기존 리소스 해제
            
            m_data = other.m_data;
            m_size = other.m_size;
            
            other.m_data = nullptr;
            other.m_size = 0;
        }
        return *this;
    }

private:
    int* m_data;
    size_t m_size;
};
```

### 7.4 noexcept

이동 연산에는 `noexcept`를 붙여야 합니다:

```cpp
Buffer(Buffer&& other) noexcept;
Buffer& operator=(Buffer&& other) noexcept;
```

`noexcept`가 없으면 `std::vector` 등이 이동 대신 복사를 사용합니다.

---

## 8. 실전 패턴: Pimpl

### 8.1 Pimpl (Pointer to Implementation)

컴파일 의존성을 줄이는 패턴:

```cpp
// Widget.h (공개 헤더)
class Widget {
public:
    Widget();
    ~Widget();
    
    void doSomething();

private:
    class Impl;  // 전방 선언만
    std::unique_ptr<Impl> m_pImpl;
};

// Widget.cpp (구현)
class Widget::Impl {
public:
    void doSomething() {
        // 실제 구현
    }
    
private:
    // 복잡한 멤버들 (공개 헤더에서 숨김)
    std::vector<std::string> m_data;
    ComPtr<ID3D11Device> m_device;
};

Widget::Widget() : m_pImpl(std::make_unique<Impl>()) {}
Widget::~Widget() = default;  // cpp에서 정의 필요

void Widget::doSomething() {
    m_pImpl->doSomething();
}
```

---

## ✅ 체크리스트

- [ ] RAII 패턴의 원리 설명 가능
- [ ] unique_ptr vs shared_ptr 차이 설명 가능
- [ ] 순환 참조 문제와 weak_ptr 해결 방법 이해
- [ ] make_unique/make_shared를 사용해야 하는 이유 이해
- [ ] ComPtr 기본 사용법 숙지
- [ ] std::move의 의미 이해
- [ ] noexcept를 붙여야 하는 이유 이해

---

## 🔗 다음 문서

[현대 C++ 기능 (C++11/14/17/20)](03-modern-cpp-features.md)으로 이동하세요.
