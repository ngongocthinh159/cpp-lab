#include <string>
#include <cstring>

namespace Viewer {
  class DirectoryViewer {
  public:
    DirectoryViewer(const char* dir_path) : dir_path(dir_path) {
      done_depth = new bool[max_depth + 1];
      memset(done_depth, 0, (max_depth + 1) * sizeof(*done_depth));
      done_depth[0] = 1;
    }
    void print_dir();
    ~DirectoryViewer() {
      delete[] done_depth;
    }
  private:
    static constexpr int padding = 4;
    static constexpr int max_depth = 6;
    bool *done_depth;
    const char *dir_path;
    void print_dir_recur(const std::string&, int, bool*);
    std::string get_prefix(int, bool*);
  };
}
