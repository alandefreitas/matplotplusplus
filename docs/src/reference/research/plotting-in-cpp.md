# Ways to Plot in C++

Modern C++ is being used for a variety of scientific applications, and this environment can benefit considerably from graphics libraries that attend to the typical [aims](plotting-libraries.md#three-aims) of scientific data visualization. Besides the option of exporting results to other environments, the customary alternatives in C++ are either non-dedicated libraries that depend on existing user interfaces or bindings to other languages. While C++ has been valuable for a variety of scientific problems, these alternatives do not attend to the aims we habitually expect from scientific libraries.

## Bindings

One possibility is to use bindings to libraries meant for other high-level languages, such as Matplotlib. One such solution is matplotlib-cpp [@evers2019]. These bindings create a convenient environment without too much effort on the user side. For instance, one can produce a line plot in matplotlib-cpp by

<!-- not tested: code of matplotlib-cpp, another library -->
```cpp
plt::plot(x,y);
```

However, these bindings (i) might create the necessity of large extra dependencies in our project, (ii) could partially eliminate the performance advantages for which developers are likely to have transitioned to C++, (iii) have an integration cost that affects the productivity [aim](plotting-libraries.md#three-aims), (iv) would make integration with native GUIs tough or even impracticable in some circumstances, (v) rely on the maintainers to catch up with the primary package, and (vi) are invariably restricted by the features of the original library.

In these situations, depending on the complexity of the project and how much the programmers need data visualization, a more suitable possibility might be to leave the C++ environment entirely, which might be proper to some projects but, as [argued for C++](cpp-for-scientific-computing.md), could deny programmers of gains C++ can offer to many high-performance projects.

## Exporting Data

A customary solution among C++ programmers is to export the data from a C++ application in a common format to other environments. The most informal format for exporting data is probably files with Comma-Separated Values (CSV). Excel, Gnuplot, Matlab, or Python can effortlessly import these files.

The benefit of this strategy is that programmers can use other mechanisms to produce high-quality plots that are suitable for scientific publications while bypassing the nuisance of learning, integrating, or even implementing a native library. However, this hand-operated method is very unproductive in terms of development cost. Data visualization cannot occur interactively, so the user cannot watch the relevant metrics in real-time. This makes the development cycle longer since various failures cannot be recognized until all experiments are finished.

If we avoid this manual process by programmatically exporting and importing the data in real-time to the secondary environment, we can get quasi-interactive plots. However, this requires a significantly higher development cost that could be better employed on the main project. Besides, if plots are refreshed very frequently, this would be comparable to a cumbersome and wasteful implementation of bindings, inheriting all [their difficulties](#bindings).

## Plotting Widgets

There are innumerable libraries for GUIs in C++. GUI libraries in other programming languages are often bindings to these libraries.

??? note "Some GUI libraries in C++"

    Some representative examples are Qt, wxWidgets, Dear ImGui, Webview, Nana, gtkmm, FLTK, JUCE, Fox toolkit, CEGUI, Sciter, MiniGUI, GuiLite, and Elements [@qt2020; @wxwidgets2020; @cornut2020; @zaitsev2020; @hao2020; @cumming2020; @storer2020; @vanderzijp2020; @cegui2020; @sciter2020; @wei2020; @idea4good2020; @deguzman2020].

There are usually plotting widgets for these libraries. For instance, Qt has its objects for Charts. Libraries such as QCustomPlot [@eichhammer2020] can further extend these functionalities. Dear ImGui also incorporates objects for simplistic line plots and histograms. ImPlot [@pezent2020] provides additional objects for shaded plots, scatter plots, bar graphs, error bars, pie charts, and heatmaps. Some different libraries, like Webview, can take full advantage of any other plotting libraries for HTML.

Despite being normally quite restricted in their functionalities, plotting widgets for GUI libraries have many advantages. Once a project has settled on a GUI library for the application, these plotting widgets are appropriate for incorporating supplemental plots into graphical interfaces. They enable interactive plots that communicate excellently with the main application and the final user.

However, these are not suited for prototyping or scientific computing. If the programmer has not already committed to a given GUI library for the project, including these libraries merely for producing plots to observe data might be more costly in terms of development time than the main application. This is particularly true for the initial stages of scientific applications where there is regularly no need for a user interface at all. However, in high-performance computing, these early stages of prototypes might be when we demand data visualization the most. This defeats the productivity [aim](plotting-libraries.md#three-aims). A second obstacle with these widgets is that they are usually not meant to produce high-quality graphics for scientific publications. This makes it more troublesome to communicate results.

## Gnuplot Pipes

A popular solution for plots in C++ is to create a pipe to a process running Gnuplot through direct commands. Gnuplot-Iostream [@stahlke2020] implements an [`ostream`][std::basic_ostream] object that can communicate programmatically with Gnuplot. The chief benefit of this procedure is that we can interactively manage Gnuplot without multiple dependencies.

Besides the general [weaknesses of bindings](#bindings), process pipes to Gnuplot require programmers to compose functions that form strings with the source code to create a given plot in Gnuplot. The user needs to study a different language for plots and this might involve an extensive number of commands even for uncomplicated line plots, which does not make plotting as smooth as expected from data visualization libraries.
