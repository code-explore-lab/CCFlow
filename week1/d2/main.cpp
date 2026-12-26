#include <iostream>
#include <memory>
#include <mutex>
#include <optional>
#include <shared_mutex>
#include <string>
#include <string_view>
#include <thread>

class FileGuard {
public:
  explicit FileGuard(FILE *f) : fp(f) {}
  ~FileGuard() {
    if (fp)
      fclose(fp);
    std::cout << "RAII: file closed\n";
  }
  FileGuard(const FileGuard &) = delete;
  FileGuard &operator=(const FileGuard &) = delete;

private:
  FILE *fp = nullptr;
};
int main() {
  FILE *raw = fopen("/dev/null", "r");
  FileGuard fg(raw);

  auto uptr = std::make_unique<int>(100);
  std::cout << "unique_ptr value: " << *uptr << "\n";

  std::optional<std::string> opt_val = "hello opt";
  if (opt_val) {
    std::cout << "optional: " << *opt_val << "\n";
  }
  // string_view 不持有内存
  std::string s = "abcdef";
  std::string_view sv(s);
  std::cout << "string_view: " << sv << "\n";
  // C++17 读写锁
  std::shared_mutex rw_mtx;
  // 读锁 shared_lock
  std::shared_lock<std::shared_mutex> rlock(rw_mtx);
  // 写锁 unique_lock<std::shared_mutex>
  std::thread t([]() { std::cout << "thread run\n"; });
  t.join();
  return 0;
}