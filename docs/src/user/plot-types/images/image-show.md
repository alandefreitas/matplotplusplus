# Image Show

```cpp
imshow(image);
```

===! "Plot"

    [![example_imshow_1](../../examples/images/imshow/imshow_1.png)](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/gallery/images/imshow/imshow_1.cpp)

=== "C++"

    ```cpp
    --8<-- "examples/gallery/images/imshow/imshow_1.cpp"
    ```

**More Examples:**

===! "Plot"

    [![example_imshow_2](../../examples/images/imshow/imshow_2.png)](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/gallery/images/imshow/imshow_2.cpp)

=== "C++"

    ```cpp
    --8<-- "examples/gallery/images/imshow/imshow_2.cpp"
    ```

===! "Plot"

    [![example_imshow_3](../../examples/images/imshow/imshow_3.svg)](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/gallery/images/imshow/imshow_3.cpp)

=== "C++"

    ```cpp
    --8<-- "examples/gallery/images/imshow/imshow_3.cpp"
    ```

===! "Plot"

    [![example_imshow_4](../../examples/images/imshow/imshow_4.png)](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/gallery/images/imshow/imshow_4.cpp)

=== "C++"

    ```cpp
    --8<-- "examples/gallery/images/imshow/imshow_4.cpp"
    ```

===! "Plot"

    [![example_imshow_5](../../examples/images/imshow/imshow_5.png)](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/gallery/images/imshow/imshow_5.cpp)

=== "C++"

    ```cpp
    --8<-- "examples/gallery/images/imshow/imshow_5.cpp"
    ```

===! "Plot"

    [![example_imshow_6](../../examples/images/imshow/imshow_6.png)](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/gallery/images/imshow/imshow_6.cpp)

=== "C++"

    ```cpp
    --8<-- "examples/gallery/images/imshow/imshow_6.cpp"
    ```

===! "Plot"

    [![example_imshow_7](../../examples/images/imshow/imshow_7.png)](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/gallery/images/imshow/imshow_7.cpp)

=== "C++"

    ```cpp
    --8<-- "examples/gallery/images/imshow/imshow_7.cpp"
    ```

===! "Plot"

    [![example_imshow_8](../../examples/images/imshow/imshow_8.png)](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/gallery/images/imshow/imshow_8.cpp)

=== "C++"

    ```cpp
    --8<-- "examples/gallery/images/imshow/imshow_8.cpp"
    ```

===! "Plot"

    [![example_imshow_9](../../examples/images/imshow/imshow_9.svg)](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/gallery/images/imshow/imshow_9.cpp)

=== "C++"

    ```cpp
    --8<-- "examples/gallery/images/imshow/imshow_9.cpp"
    ```

===! "Plot"

    [![example_imshow_10](../../examples/images/imshow/imshow_10.svg)](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/gallery/images/imshow/imshow_10.cpp)

=== "C++"

    ```cpp
    --8<-- "examples/gallery/images/imshow/imshow_10.cpp"
    ```

===! "Plot"

    [![example_imshow_11](../../examples/images/imshow/imshow_11.png)](https://github.com/alandefreitas/matplotplusplus/blob/master/examples/gallery/images/imshow/imshow_11.cpp)

=== "C++"

    ```cpp
    --8<-- "examples/gallery/images/imshow/imshow_11.cpp"
    ```

These subcategories depend on the `matrix` class. The `matrix` class can have up to four matrices. If it has only one matrix, it is represented with a colormap. If it has three matrices, they represent the red, green, and blue channels. If it has four matrices, the fourth matrix represents an alpha channel to control the transparency of each pixel.

We use the CImg library to load and save images. CImg can handle many common image formats as long as it has access to the appropriate libraries. The **Matplot++** build script will look at compile-time for the following optional libraries: JPEG, TIFF, ZLIB, PNG, LAPACK, BLAS, OpenCV, X11, fftw3, OpenEXR, and Magick++. The build script will attempt to link all libraries from this list to **Matplot++**.

**Matplot++** includes a few convenience functions to manipulate matrices with images: `imread`, `rgb2gray`, `gray2rgb`, `imresize`, and `imwrite`. All these functions work with lists of matrices.
