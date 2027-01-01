#include <cstdio>
#include <iostream>
#include <format>
#include <string_view>
#include <sys/types.h>
#include <dirent.h>
#include <string>
#include <cstring>
#include "DirectoryViewer.h"

namespace Viewer {
  void DirectoryViewer::print_dir() {
    std::string path(dir_path);
    std::cout << std::format("{}/\n", path);
    bool done_depth[max_depth + 1];
    memset(done_depth, 0, sizeof done_depth);
    done_depth[0] = 1;
    print_dir_recur(path, 1, done_depth);
  }
  
  void DirectoryViewer::print_dir_recur(const std::string &path, int depth, bool *done_depth) {
    if (depth > max_depth) return;
    
    auto filter = [](const dirent *entry) -> int {
      std::string_view view(entry->d_name);
      if (view == "." || view == "..") return 0;
      return 1;
    };
    dirent **entries;
  
    int count = scandir(path.c_str(), &entries, filter, alphasort);
  
    if (count == -1) {
      std::perror("scan dir error");
      return;
    }
  
    for (int i = 0; i < count; ++i) {
      dirent *ep = entries[i];
      if (i == count - 1) done_depth[depth] = 1;
      if (ep->d_type == DT_DIR) { // directory
        std::cout << std::format("{}{}/\n", get_prefix(depth, done_depth), ep->d_name);
        print_dir_recur(path + "/" + ep->d_name, depth + 1, done_depth);
      } else if (ep->d_type == DT_REG) { // regular file
        std::cout << std::format("{}{}\n", get_prefix(depth, done_depth), ep->d_name);
      } else {
        std::cout << std::format("{}unrecognized: {}\n", get_prefix(depth, done_depth), ep->d_name);
      }
      if (i == count - 1) done_depth[depth] = 0;

       std::free(ep);
    }
    
    std::free(entries);
  }
  
  std::string DirectoryViewer::get_prefix(int depth, bool *done_depth) {
    std::string res = "";
    for (int cdepth = 1; cdepth < depth; cdepth++) {
      res += done_depth[cdepth] ? " " : "│";
      for (int i = 0; i < padding; ++i) res += ' ';
    }
    res += done_depth[depth] ? "└── " : "├── ";
    return res;
  }
}
