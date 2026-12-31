# Logarithmic Scales

Use a log scale when the values go from small to very large, such as 1 to 10,000. It also shows how the data grows, because some curves turn into straight lines.

Take a power of `x` and an exponential of `x`:

```cpp
--8<-- "tests/documentation/logarithmic_scales.cpp:data"
```

![The same two curves with linear scales, a log x axis, a log y axis and both](../img/subplots/log-scales.svg)

| Call | Log scale on | Straight line for |
|---|---|---|
| `plot` | None | A linear relation |
| [`semilogx`][matplot::semilogx] | `x` | A logarithm of `x` |
| [`semilogy`][matplot::semilogy] | `y` | An exponential of `x` |
| [`loglog`][matplot::loglog] | `x` and `y` | A power of `x` |

## Log Scale Functions

The three functions take the same arguments as `plot`:

===! "semilogy"

    ```cpp
    --8<-- "tests/documentation/logarithmic_scales.cpp:semilogy"
    ```

=== "semilogx"

    ```cpp
    --8<-- "tests/documentation/logarithmic_scales.cpp:semilogx"
    ```

=== "loglog"

    ```cpp
    --8<-- "tests/documentation/logarithmic_scales.cpp:loglog"
    ```

## Axis Scale

For other plots, set the scale of the axis:

```cpp
--8<-- "tests/documentation/logarithmic_scales.cpp:change"
```

![The same exponential with a linear and a logarithmic scale of y](../img/subplots/axis-scale.svg)

## Grid Lines

A log axis shows its grid and minor grid, so you can read values between the powers of 10. This changes if you call [`grid`](ticks-and-grid.md#grid) yourself.

## Common Mistakes

* **The next plot is still logarithmic.** The scale belongs to the subplot, so it stays when you plot again, and after `cla()`. Set it back to `linear`, as above, or use a new figure.
* **Points are missing.** Zero and negative numbers have no logarithm, so a log axis does not draw them.

## Functions

<div class="gallery" markdown>

- [![](../examples/line_plot/loglog/loglog_1.svg){ loading=lazy } Loglog Plot](../../gallery/line-plots/loglog-plot/index.md) `loglog(x, y)`
- [![](../examples/line_plot/semilogx/semilogx_1.svg){ loading=lazy } Semilogx Plot](../../gallery/line-plots/semilogx-plot/index.md) `semilogx(x, y)`
- [![](../examples/line_plot/semilogy/semilogy_1.svg){ loading=lazy } Semilogy Plot](../../gallery/line-plots/semilogy-plot/index.md) `semilogy(x, y)`

</div>
