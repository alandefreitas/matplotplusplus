# C++ for Scientific Computing

Since C++11, often referred to as Modern C++, C++ has become a very useful language for scientific computing.

## Modern C++

Modern C++ caught up with most high-level programming languages through features such as:

* **Expressiveness**: functional programming, type inference, structured binding declarations, ranges, and concepts
* **Safety and resources**: smart pointers, variant types, and move semantics
* **Compile-time work**: constant expressions

```cpp
--8<-- "tests/documentation/cpp_for_scientific_computing.cpp:modern"
```

C++ implemented these innovations without dropping its **zero-overhead principle**, so high-performance code stays expedient.

## Reasons for C++

There are several compelling reasons to use C++ in scientific computing.

### Performance

Scientific applications that rely on approximations through **iterative heuristics** tend to benefit the greatest from C++. Here, a random search evaluates a cost function millions of times:

```cpp
--8<-- "tests/documentation/cpp_for_scientific_computing.cpp:heuristic"
```

### Numeric Libraries

There are many reliable numeric libraries available for C++. For instance, [Eigen](https://libeigen.gitlab.io/eigen/docs-nightly/group__TutorialLinearAlgebra.html) solves a linear system in a few lines:

<!-- not tested: code of Eigen, another library -->
```cpp
#include <Eigen/Dense>

Eigen::Vector3f solve() {
    Eigen::Matrix3f A;
    Eigen::Vector3f b;
    A << 1, 2, 3, 4, 5, 6, 7, 8, 10;
    b << 3, 3, 4;
    return A.colPivHouseholderQr().solve(b);
}
```

### Integration and Bindings

It is easy to integrate C++ libraries into other languages and tools. One can always call C++ code from Python, Matlab, or R, for instance.

Modern libraries, such as [PyBind11](https://pybind11.readthedocs.io/en/stable/basics.html) [@jakob2017], expedite the generation of bindings between C++ and Python:

=== "C++ Module"

    <!-- not tested: code of PyBind11, another library -->
    ```cpp
    #include <pybind11/pybind11.h>

    int add(int i, int j) { return i + j; }

    PYBIND11_MODULE(example, m) {
        m.def("add", &add, "A function that adds two numbers");
    }
    ```

=== "Python Caller"

    ```python
    import example

    example.add(1, 2)  # 3
    ```

As Python became popular, it also became very common to write the most computationally expensive pieces of a Python project in C++. A representative illustration of this strategy is the TensorFlow library [@abadi2016]. Bindings make it easy for C++ programmers to provide performance to libraries in other programming languages.

### Licenses

There is no necessity of special licenses, like in Matlab. For instance, a free compiler such as GCC or Clang is enough to build and run a program:

```bash
g++ -std=c++17 -O2 model.cpp -o model
./model
```

### Distribution

If you intend to distribute your compiled code, high-performance machine code circumvents the necessity of prototypes in one language and a second implementation of the successful experiments.

```mermaid
flowchart TD
    subgraph two ["Two Languages"]
        a["Prototype in another language"] --> b["Successful experiments"] --> c["All the work again in C++"] --> d["Product"]
    end
    subgraph one ["One Language"]
        e["Prototype in C++"] --> f["Successful experiments"] --> g["Product"]
    end
```

## Interactive Experiments

The C++ compilation process is the source of its performance. It might be oftentimes inconvenient to data scientists, who want to smoothly experiment with data more dynamically. Two options alleviate this obstacle.

**A C++ interpreter.** CERN's ROOT data analysis framework [@antcheva2011] provides Cling [@vasilev2012]. A session at the [ROOT prompt](https://root.cern/manual/first_steps_with_root/):

```text
root [0] 21+21
(int) 42
root [1] sqrt(42)
(double) 6.4807407
```

**Smaller shared libraries** with a build tool, which makes the compilation process greatly faster. With the targets below, a change in `plots.cpp` compiles and links the small `plots` library and links `app`, but the model is not linked again:

```cmake
add_library(model SHARED model.cpp)
add_library(plots SHARED plots.cpp)
add_executable(app main.cpp)
target_link_libraries(app PRIVATE model plots)
```

## Cross-Platform Builds

The absence of a cross-platform building system used to be a limitation of C++ for scientific computing. Many C++ projects are now based on CMake [@martin2010], a set of tools for platform and compiler independent software.

With the broad adoption of CMake, projects can be easily rebuilt on different platforms. Some IDEs, such as CLion, can use CMake for their C++ projects.

=== "Native"

    ```bash
    cmake -S . -B build
    cmake --build build
    ```

=== "Web"

    CMake with [Emscripten](https://emscripten.org/docs/compiling/CMake.html) [@zakai2011] makes it possible to even run high-performance C++ on the web with near-native speed.

    ```bash
    emcmake cmake -S . -B build-web
    cmake --build build-web
    ```

## Dependencies

Package-management systems are likewise a relevant component of scientific programming. They allow programmers to quickly experiment with combinations of algorithms.

```mermaid
flowchart LR
    lib["A C++ library"]
    lib --> header["Header-only files"]
    lib --> download["Download by CMake"]
    lib --> manager["Package manager"]
    lib --> module["C++20 module"]
```

### Header-Only Libraries

The typical solution to share libraries in C++ used to be header-only libraries, which do not need to be separately compiled. Most packages in the Boost libraries [@schaling2011] are header-only and work well with the C++ standard library.

```cmake
find_package(Boost REQUIRED)
target_link_libraries(app PRIVATE Boost::headers)
```

**Drawbacks:** header-only libraries lead to longer compilation times. Large libraries, such as Boost, might also include too many unnecessary dependencies in a project.

### Downloads by CMake

CMake introduces commands such as `ExternalProject` and `FetchContent` to add custom targets to a project, as an alternative to header-only libraries. These commands can download subprojects from usual URLs or Git repositories.

```cmake
include(FetchContent)
FetchContent_Declare(
  fmt
  GIT_REPOSITORY https://github.com/fmtlib/fmt.git
  GIT_TAG 11.0.2)
FetchContent_MakeAvailable(fmt)
target_link_libraries(app PRIVATE fmt::fmt)
```

If the external project is header-only or also based on CMake, the integration is particularly straightforward.

### Package Managers

Some tools extend these features to provide light dependency management. Others are more elaborate package managers.

=== "CPM.cmake"

    [CPM.cmake](https://github.com/cpm-cmake/CPM.cmake) [@melchior2020] extends the download commands of CMake:

    ```cmake
    include(cmake/CPM.cmake)
    CPMAddPackage("gh:fmtlib/fmt#11.0.2")
    target_link_libraries(app PRIVATE fmt::fmt)
    ```

=== "Conan"

    [Conan](https://docs.conan.io/2/tutorial/consuming_packages/build_simple_cmake_project.html) [@conan2020] reads the list of packages in `conanfile.txt`:

    ```ini
    [requires]
    fmt/11.0.2

    [generators]
    CMakeDeps
    CMakeToolchain
    ```

    ```cmake
    find_package(fmt REQUIRED)
    target_link_libraries(app PRIVATE fmt::fmt)
    ```

=== "Hunter"

    [Hunter](https://hunter.readthedocs.io/en/latest/quick-start/boost-components.html) [@baratov2019] installs packages from CMake, after its `HunterGate` setup:

    ```cmake
    hunter_add_package(fmt)
    find_package(fmt CONFIG REQUIRED)
    target_link_libraries(app PRIVATE fmt::fmt)
    ```

### C++20 Modules

C++20 added modules, which overcome the constraints of header files and make it more accessible to provide packages to existing projects.

=== "Module"

    <!-- not tested: a C++20 module, the documentation tests build as C++17 -->
    ```cpp
    export module math;

    export double square(double x) { return x * x; }
    ```

=== "User"

    <!-- not tested: a C++20 module, the documentation tests build as C++17 -->
    ```cpp
    import math;

    int main() { return square(2) == 4 ? 0 : 1; }
    ```

## Data Structures

The standard library in Modern C++ offers many data structures based on templates with minimal computational overhead. This is an extra opportunity for data scientists to optimize their code in styles that are impractical in more simplistic high-level languages.

For instance, Matlab is extremely comfortable for matrix operations. It might become quite inconvenient for projects whose performance depends profoundly on more distinct data structures, such as a priority queue:

```cpp
--8<-- "tests/documentation/cpp_for_scientific_computing.cpp:structures"
```

## Graphics and Data Visualization

There are innumerable C++ libraries for Graphical User Interfaces (GUIs) and low-level High-Performance Graphics.

C++ is becoming increasingly more suitable to scientific applications. In this context, programmers must have access to libraries for accessible data visualization, for the very same purposes of [data visualization](plotting-libraries.md#data-visualization).
