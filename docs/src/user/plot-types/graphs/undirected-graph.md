# Undirected Graph

```cpp
graph(edges);
```

===! "Plot"

    [![example_graph_1](../../examples/graphs/graph/graph_1.svg)](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/gallery/graphs/graph/graph_1.cpp)

=== "C++"

    ```cpp
    --8<-- "examples/gallery/graphs/graph/graph_1.cpp"
    ```

**More Examples:**

===! "Plot"

    [![example_graph_2](../../examples/graphs/graph/graph_2.svg)](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/gallery/graphs/graph/graph_2.cpp)

=== "C++"

    ```cpp
    --8<-- "examples/gallery/graphs/graph/graph_2.cpp"
    ```

===! "Plot"

    [![example_graph_3](../../examples/graphs/graph/graph_3.svg)](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/gallery/graphs/graph/graph_3.cpp)

=== "C++"

    ```cpp
    --8<-- "examples/gallery/graphs/graph/graph_3.cpp"
    ```

===! "Plot"

    [![example_graph_4](../../examples/graphs/graph/graph_4.svg)](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/gallery/graphs/graph/graph_4.cpp)

=== "C++"

    ```cpp
    --8<-- "examples/gallery/graphs/graph/graph_4.cpp"
    ```

===! "Plot"

    [![example_graph_5](../../examples/graphs/graph/graph_5.svg)](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/gallery/graphs/graph/graph_5.cpp)

=== "C++"

    ```cpp
    --8<-- "examples/gallery/graphs/graph/graph_5.cpp"
    ```

All these subcategories depend on the `network` class. Graphs are abstract structures that represent objects and relationships between these objects. The objects are represented as vertices and the relationships are depicted as edges.

In an abstract graph, the vertices have no specific position in space. Mathematically, a graph does not depend on its layout. However, the graph layout has a large impact on its understandability. The `network` class can calculate appropriate positions for graph vertices with several algorithms: Kamada Kawai algorithm, Fruchterman-Reingold algorithm, circle layout, random layout, and automatic layout.

The implementation of the Kamada Kawai and Fruchterman-Reingold algorithms depend on the NodeSoup library. The automatic layout uses the Kamada Kawai algorithm for small graphs and the Fruchterman-Reingold algorithm for larger graphs.
