# Word Cloud

```cpp
wordcloud(text, black_list);
```

===! "Plot"

    [![example_wordcloud_1](../../examples/data_distribution/wordcloud/wordcloud_1.png)](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/gallery/data_distribution/wordcloud/wordcloud_1.cpp)

=== "C++"

    ```cpp
    --8<-- "examples/gallery/data_distribution/wordcloud/wordcloud_1.cpp"
    ```

**More Examples:**

===! "Plot"

    [![example_wordcloud_3](../../examples/data_distribution/wordcloud/wordcloud_3.png)](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/gallery/data_distribution/wordcloud/wordcloud_3.cpp)

=== "C++"

    ```cpp
    --8<-- "examples/gallery/data_distribution/wordcloud/wordcloud_3.cpp"
    ```

===! "Plot"

    [![example_wordcloud_4](../../examples/data_distribution/wordcloud/wordcloud_4.png)](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/gallery/data_distribution/wordcloud/wordcloud_4.cpp)

=== "C++"

    ```cpp
    --8<-- "examples/gallery/data_distribution/wordcloud/wordcloud_4.cpp"
    ```

===! "Plot"

    [![example_wordcloud_4](../../examples/data_distribution/wordcloud/wordcloud_4.png)](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/gallery/data_distribution/wordcloud/wordcloud_4.cpp)

=== "C++"

    ```cpp
    --8<-- "examples/gallery/data_distribution/wordcloud/wordcloud_4.cpp"
    ```

Word clouds are generated from text or pairs of words and their frequency. After attributing a size proportional to each word frequency, the algorithm to position the labels iterates words from the largest to the smallest. For each word, it spins the word in polar coordinates converted to Cartesian coordinates until it does not overlap with any other word.

By default, the colors and the sizes depend on the word frequencies. We can customize the colors by passing a third parameter to the `wordcloud` function.
