# libcvault Library Reference

## 1. Overview

This project is implemented as a C++ library rather than a standalone command-line application. It provides reusable functions that can be linked into another program.

The library includes:

- directory traversal(recursive) with file metadata collection
- file count and total byte-size computation
- ascending sort by file size
- maximum file size lookup
- filename-based search
- line count for text files
- file name lookup
- file size lookup
- file list access


## 2. Build and Integration

### 2.1 Requirements
- **Compiler:** A C++17-compatible compiler
- **Standard library:** Support for `<filesystem>`

### 2.2 Example build

- Compile the implementation file into an object file:
    ```bash
    g++ -std=c++17 -c main.cpp -o libcvault.o
    ```

- Then link it with your application source:
    ```bash
    g++ -std=c++17 my_app.cpp libcvault.o -o my_app
    ```
- To create a static library:
    ```bash
    ar rcs libcvault.a libcvault.o
    ```


## 3. Public interface and compatibility

libcvault's supported public interface is **C++17**, declared in `head.hpp`.
Although the functions are declared and defined with C language linkage, this
is not a C API: the header uses C++ syntax and exposes `fileStructure`, which
contains `std::string`. C programs cannot include this header or safely
interpret that struct.

The C language linkage does not make the interface ABI-stable. No binary
compatibility is promised across compiler or standard-library implementations,
build configurations, or library versions. Rebuild consumers against the
matching header and library.

The library keeps one process-wide file list and filename lookup map. Calls
that populate or sort the list are not synchronized; callers must serialize
access when using the library concurrently.

## 4. API Reference

Include the header:
```cpp
#include "head.hpp"
```

### Loading and querying files

`int populateData(const char* path = ".");`

Recursively scans `path` for regular files and records each file's path
relative to the scan root and its size in bytes. Entries for which permission
is denied may be skipped. A successful scan replaces the previous file list
and lookup map; a failed scan leaves the previous successful results in place.

Return values:

- `0` — success
- `-1` — path does not exist
- `-2` — path is not a directory
- `-3` — filesystem error during scanning
- `-4` — another exception during scanning
- `-5` — a file size cannot be represented as `long long`
- `-6` — file count exceeds the supported `int` range

Path construction and the existence/type checks happen before the scan's
exception handlers, so exceptions raised during those checks may propagate to
the C++ caller.

`long long int getTotalBytes();`

Returns the total size in bytes of the current file list, or `-7` if summing
the sizes would overflow `long long`. An empty list returns `0`.

`int getFileCount();`

Returns the number of files in the current list.

`long long int searchFile(const char* fname);`

Looks up an exact relative filename from the last successful scan and returns
its size in bytes. Returns `-3` if `fname` is null or no matching name exists.
Sorting the file list does not change this lookup map.

`long long int maxFile();`

Returns the largest file size in the current list, or `-1` when the list is
empty.

### Ordering and indexed access

`void sortFileOnByte();`

Sorts the current list by ascending file size.

`void sortFileOnName();`

Sorts the current list by ascending filename (the relative path string).

`const char* getFileName(int index);`

Returns a borrowed pointer to the filename at `index`. The index must be in
`[0, getFileCount())`; it is not checked, and an invalid index has undefined
behavior. Do not retain the pointer across a successful `populateData` call or
either sort.

`long long int getFileSize(int index);`

Returns the size in bytes at `index`. The index must be in
`[0, getFileCount())`; it is not checked, and an invalid index has undefined
behavior.

`const fileStructure* getFiles(size_t* out_count);`

Returns a borrowed pointer to the contiguous internal array and, when
`out_count` is non-null, writes the number of records to it. Returns `nullptr`
when the list is empty. The pointer is invalidated by the next successful
`populateData` call. Sorting preserves the array allocation but changes the
records' order; treat the contents as read-only.

### Other utility

`long int lineCount(const char* filepath);`

Opens the specified file and returns the number of lines read using
`std::getline`. An empty file returns `0`; a file that cannot be opened
returns `-1`.

