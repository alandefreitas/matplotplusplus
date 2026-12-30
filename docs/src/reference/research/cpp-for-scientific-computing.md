# C++ for Scientific Computing

Since C++11, often referred to as Modern C++, C++ has become a very useful language for scientific computing. Features such as functional programming, type inference, constant expressions, structured binding declarations, ranges, concepts, smart pointers, variant types, and move semantics enabled C++ to catch up with most high-level programming languages. At the same time, C++ was capable of implementing these innovations without dropping its zero-overhead principle, which makes high-performance code expedient.

There are several compelling reasons to use C++ in scientific computing:

* Performance: scientific applications that rely on approximations through iterative heuristics tend to benefit the greatest from C++.
* Numeric libraries: there are many reliable numeric libraries available for C++.
* Integration: it is easy to integrate C++ libraries into other languages and tools.
* Licenses: there is no necessity of special licenses, like in Matlab.
* Bindings: one can always call their C++ code from Python, Matlab, or R, for instance.
* Distribution: if you intend to distribute your compiled code, high-performance machine code circumvents the necessity of creating prototypes in one programming language and then repeating all the work once your experiments are successful.

As Python became popular, it also became very common to write the most computationally expensive pieces of a Python project in C++. A representative illustration of this strategy is the TensorFlow library [@abadi2016]. Modern libraries, such as PyBind11 [@jakob2017], expedite the generation of bindings connecting the two languages, making it easy for C++ programmers to provide performance to libraries in other programming languages.

Although the C++ compilation process is how it accomplishes its performance, it might be oftentimes inconvenient to data scientists, who want to smoothly experiment with data more dynamically. An intermediary solution in this regard is CERN's ROOT data analysis framework [@antcheva2011], which provides Cling [@vasilev2012], a C++ interpreter. Another option to alleviate this obstacle is to maintain smaller shared libraries with a build tool, which makes the compilation process greatly faster.

The absence of a cross-platform building system used to be a limitation of C++ over other languages for scientific computing. However, many C++ projects are now based on CMake [@martin2010], which is a set of tools for building platform and compiler independent software. With the broad adoption of CMake, projects can be easily rebuilt on different platforms. Combining CMake and Emscripten [@zakai2011] makes it possible to even run high-performance C++ on the web with near-native speed. Some IDEs, such as CLion and Cevelop, can use CMake for their C++ projects.

Package-management systems are likewise a relevant component of scientific programming, as they allow programmers to quickly experiment with combinations of algorithms. The typical solution to share libraries in C++ used to be header-only libraries, which do not need to be separately compiled. Most packages in the Boost libraries [@schaling2011] are header-only and work well with the C++ standard library. However, header-only libraries lead to longer compilation times and large libraries, such as Boost, might include too many unnecessary dependencies in our projects.

An alternative to header-only libraries has been incorporated into CMake. CMake introduces commands such as `ExternalProject` and `FetchContent` to add custom targets to a project. These commands can download subprojects from usual URLs or Git repositories. If the external project is header-only or also based on CMake, the integration is particularly straightforward. Some packages, such as CPM.cmake [@melchior2020], extend these features to provide light dependency management to C++ projects. Other packages, such as Conan [@conan2020] and Hunter [@baratov2019], provide more elaborate package managers. Finally, C++20 added modules, which overcome the constraints of header files and make it more accessible to provide packages to existing projects.

The standard library in Modern C++ offers many data structures based on templates with minimal computational overhead. This is an extra opportunity for data scientists to optimize their code in styles that are impractical in more simplistic high-level languages. For instance, while Matlab is extremely comfortable for matrix operations, it might become quite inconvenient for projects whose performance depends profoundly on more distinct data structures.

There are innumerable C++ libraries for Graphical User Interfaces (GUIs) and low-level High-Performance Graphics. However, in a context where C++ is becoming increasingly more suitable to scientific applications, programmers must have access to libraries for accessible data visualization, for the very same purposes of [data visualization](plotting-libraries.md#data-visualization).
