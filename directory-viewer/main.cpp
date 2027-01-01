#include <iostream>
#include "DirectoryViewer.h"

int main(int argc, const char *argv[]) {
  if (argc != 2) {
    std::cout << "usage: ./viewer path\n";
    return 1;
  }

  Viewer::DirectoryViewer directoryViewer(argv[1]);
  directoryViewer.print_dir();

  return 0;
}