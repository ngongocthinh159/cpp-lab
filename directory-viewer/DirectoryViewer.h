#include <string>

namespace Viewer {
  class DirectoryViewer {
  public:
    DirectoryViewer(const char* dir_path) : dir_path(dir_path) {}
    void print_dir();
  private:
    static constexpr int padding = 4;
    static constexpr int max_depth = 6;
    const char *dir_path;
    void print_dir_recur(const std::string&, int, bool*);
    std::string get_prefix(int, bool*);
  };
}
