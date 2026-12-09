
#ifndef HEAD_HPP
#define HEAD_HPP

#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <filesystem>
#include <algorithm> 

// C++ record returned by getFiles(); this type is not C-compatible.
struct fileStructure {
  std::string name;
  long long byte_size;
};

// This is a C++ interface, not a C API. The functions have C language
// linkage, but the header depends on C++ types and syntax.
extern "C"{

  // Core Data Management
  int populateData(const char* path = ".");
      
  // Analysis and Manipulation
  void sortFileOnByte(); // internal sort
  long long int  maxFile();
  void sortFileOnName(); //for file search operation
  long long int searchFile(const char* fname);
    
  // Utility
  long int lineCount(const char* filepath);
  long long int getTotalBytes();
  int getFileCount();
  // The index must be in [0, getFileCount()). The returned name is borrowed
  // and may be invalidated by a successful populateData call or a sort.
  const char* getFileName(int index);
  // The index must be in [0, getFileCount()).
  long long int getFileSize(int index); 
  // Returns borrowed internal storage; out_count may be null. The pointer is
  // null when empty and is invalidated by a successful populateData call.
  const fileStructure* getFiles(size_t* out_count);

}
#endif
