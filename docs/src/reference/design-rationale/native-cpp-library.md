# A Native C++ Library

Modern C++ is being used for a variety of scientific applications, and this environment can benefit considerably from graphics libraries that attend to the typical [design goals](design-goals.md) of scientific data visualization. Besides the option of exporting results to other environments, the customary alternatives in C++ are either non-dedicated libraries that depend on existing user interfaces or bindings to other languages. While C++ has been valuable for a variety of scientific problems, these alternatives do not attend to the design goals we habitually expect from scientific libraries.

## Scientific Computing in C++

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

There are innumerable C++ libraries for Graphical User Interfaces (GUIs) and low-level High-Performance Graphics. However, in a context where C++ is becoming increasingly more suitable to scientific applications, programmers must have access to libraries for accessible data visualization, for the very same purposes of [data visualization](design-goals.md#data-visualization).

## Alternative: Bindings

One possibility is to use bindings to libraries meant for other high-level languages, such as Matplotlib. One such solution is matplotlib-cpp [@evers2019]. These bindings create a convenient environment without too much effort on the user side. For instance, one can produce a line plot in matplotlib-cpp by

<!-- not tested: code of matplotlib-cpp, another library -->
```cpp
plt::plot(x,y);
```

However, these bindings (i) might create the necessity of large extra dependencies in our project, (ii) could partially eliminate the performance advantages for which developers are likely to have transitioned to C++, (iii) have an integration cost that affects the productivity [design goal](design-goals.md#three-goals), (iv) would make integration with native GUIs tough or even impracticable in some circumstances, (v) rely on the maintainers to catch up with the primary package, and (vi) are invariably restricted by the features of the original library.

In these situations, depending on the complexity of the project and how much the programmers need data visualization, a more suitable possibility might be to leave the C++ environment entirely, which might be proper to some projects but, as [argued above](#scientific-computing-in-c), could deny programmers of gains C++ can offer to many high-performance projects.

## Alternative: Exporting Data

A customary solution among C++ programmers is to export the data from a C++ application in a common format to other environments. The most informal format for exporting data is probably files with Comma-Separated Values (CSV). Excel, Gnuplot, Matlab, or Python can effortlessly import these files.

The benefit of this strategy is that programmers can use other mechanisms to produce high-quality plots that are suitable for scientific publications while bypassing the nuisance of learning, integrating, or even implementing a native library. However, this hand-operated method is very unproductive in terms of development cost. Data visualization cannot occur interactively, so the user cannot watch the relevant metrics in real-time. This makes the development cycle longer since various failures cannot be recognized until all experiments are finished.

If we avoid this manual process by programmatically exporting and importing the data in real-time to the secondary environment, we can get quasi-interactive plots. However, this requires a significantly higher development cost that could be better employed on the main project. Besides, if plots are refreshed very frequently, this would be comparable to a cumbersome and wasteful implementation of bindings, inheriting all [their difficulties](#alternative-bindings).

## Alternative: Plotting Widgets

There are innumerable libraries for GUIs in C++. GUI libraries in other programming languages are often bindings to these libraries.

??? note "Some GUI libraries in C++"

    Some representative examples are Qt, wxWidgets, Dear ImGui, Webview, Nana, gtkmm, FLTK, JUCE, Fox toolkit, CEGUI, Sciter, MiniGUI, GuiLite, and Elements [@qt2020; @wxwidgets2020; @cornut2020; @zaitsev2020; @hao2020; @cumming2020; @storer2020; @vanderzijp2020; @cegui2020; @sciter2020; @wei2020; @idea4good2020; @deguzman2020].

There are usually plotting widgets for these libraries. For instance, Qt has its objects for Charts. Libraries such as QCustomPlot [@eichhammer2020] can further extend these functionalities. Dear ImGui also incorporates objects for simplistic line plots and histograms. ImPlot [@pezent2020] provides additional objects for shaded plots, scatter plots, bar graphs, error bars, pie charts, and heatmaps. Some different libraries, like Webview, can take full advantage of any other plotting libraries for HTML.

Despite being normally quite restricted in their functionalities, plotting widgets for GUI libraries have many advantages. Once a project has settled on a GUI library for the application, these plotting widgets are appropriate for incorporating supplemental plots into graphical interfaces. They enable interactive plots that communicate excellently with the main application and the final user.

However, these are not suited for prototyping or scientific computing. If the programmer has not already committed to a given GUI library for the project, including these libraries merely for producing plots to observe data might be more costly in terms of development time than the main application. This is particularly true for the initial stages of scientific applications where there is regularly no need for a user interface at all. However, in high-performance computing, these early stages of prototypes might be when we demand data visualization the most. This defeats the productivity [design goal](design-goals.md#three-goals). A second obstacle with these widgets is that they are usually not meant to produce high-quality graphics for scientific publications. This makes it more troublesome to communicate results.

## Alternative: Gnuplot Pipes

A popular solution for plots in C++ is to create a pipe to a process running Gnuplot through direct commands. Gnuplot-Iostream [@stahlke2020] implements an [`ostream`][std::basic_ostream] object that can communicate programmatically with Gnuplot. The chief benefit of this procedure is that we can interactively manage Gnuplot without multiple dependencies.

Besides the general [weaknesses of bindings](#alternative-bindings), process pipes to Gnuplot require programmers to compose functions that form strings with the source code to create a given plot in Gnuplot. The user needs to study a different language for plots and this might involve an extensive number of commands even for uncomplicated line plots, which does not make plotting as smooth as expected from data visualization libraries.

## Matplotlib and Matlab

Although the internal structure of **Matplot++** is not the same as Matplotlib or the Matlab graphics functions, all interfaces are very similar. The comparable function names are mostly intended as a convenience to the transitioning user who is not concerned about specific internal details of the library.

We cover almost all plot categories that exist in Matplotlib and Matlab. However, it seems like Matplotlib has no special plot category for networks. In Python, this can be solved with NetworkX [@networkx2020]. It is also important to note that Matlab has innumerable astounding toolboxes for various categories of problems and these toolboxes tend to include graphics for their specific domains. **Matplot++** has neither the intention nor the capacity to compete in that domain.

## For contributors

<!-- --8<-- [start:contributors] -->
Matplot++ is a native C++ library: plots do not depend on bindings to a plotting library of another language. Give functions names comparable to the ones of Matplotlib and Matlab, as a convenience to users who come from them. The internal structure does not have to be the same. Graphics for specific domains, like the ones of the Matlab toolboxes, are out of scope.

**Checked by:** review.
<!-- --8<-- [end:contributors] -->

## For users

<!-- --8<-- [start:users] -->
Matplot++ is a native C++ library for data visualization, so there is no binding to another language to set up. You can look at your data without exporting it to another tool, writing Gnuplot code, or choosing a GUI library first. Function names are similar to the ones of Matplotlib and Matlab.
<!-- --8<-- [end:users] -->
