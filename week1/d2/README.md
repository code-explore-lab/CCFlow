# D2 C++14/17 demo

Compiler: g++ 11

## 特性版本划分

- **C++14**
  - `std::make_unique<T>`（重点！C++11 只有 `make_shared`，没有 `make_unique`）
  - 泛型 lambda、lambda 捕获变量初始化
  - 变量模板、constexpr 放宽
  - RAII 本身不是 C++14 新东西，是 C++ 从一开始就有的编程范式
- **C++17**
  - `std::optional`：表示 “可能有值”
  - `std::string_view`：只读字符串视图，不持有内存
  - `std::shared_mutex`（读写锁，C++14 没有标准读写锁）
  - 结构化绑定、if constexpr、inline 变量、折叠表达式等

## 概念复习

1. **RAII**：资源获取即初始化，构造拿资源、析构自动释放，异常安全。
2. **unique_ptr**：独占所有权，不可拷贝，支持移动；make_unique 是 C++14。
3. **std::optional**：代表“可能有值、可能为空”，代替裸指针表示缺失值。
4. **string_view**：只读字符串视图，不分配内存，不能延长生命周期。
5. **shared_mutex**：读写锁，多个读者共享、写者独占。
6. 多线程：std::thread，join 等待线程结束。

## 编译运行

```bash
mkdir build && cd build
cmake ..
make
./demo
```
