# Functions and Objects

## Two Styles in Matplotlib

Matplotlib has a syntax comparable to the Matlab graphics library, which simplifies the transition from Matlab to Python for data scientists. Differently from Matlab, though, Matplotlib supports two coding styles. The first coding style uses the object-oriented class methods while the second is a wrapper around these objects to make the plots available as free-standing functions. The second coding style is designed to emulate the Matlab environment for transitioning users. In the first versions of Matplotlib, Barrett et al. had a major express plan to conceive an interface as similar as possible to Matlab [@barrett2005].

For convenience, the interface of Matplot++ has a syntax similar to Matplotlib and Matlab. This is helpful to accommodate users transitioning from these environments.

## Templates that Forward

Most free-standing functions that create plots are templated functions that use meta-programming to call the main function on the current `axes` object. If the first parameter is not an `axes_handle`, it will get an `axes_handle` from the figure registry with `gca` (Section [Work with Axes](../../user/axes-and-subplots/axes.md)) and forward all parameters to the function in this `axes` object. If the first parameter is an `axes_handle`, the template function will forward all parameters, but the first one, to this `axes` object. This use of templates for the free-standing functions keeps both coding styles maintainable by the developers.

## When a Function Needs the Axes

These two examples would generate the same plot:

=== "Free-standing functions"

    <!-- not tested: my_function is not defined -->
    ```cpp
    auto ax = gca();
    plot(ax, x, y)->color("red").line_width(2);
    my_function(ax);
    ```

=== "Object-oriented interface"

    <!-- not tested: my_function is not defined -->
    ```cpp
    auto ax = gca();
    ax->plot(x, y)->color("red").line_width(2);
    my_function(ax);
    ```

Note that, because the example needs the `axes` object for the function `my_function`, we also need to get a reference to the `axes` object with the free-standing functions. In that case, the free-standing functions are not less verbose than the object-oriented interface.

To adhere to free-standing functions, we could create two versions of `my_function`: one that receives an `axes_handle`, and a second version that would get an `axes_handle` from the figure registry and call the first version. If `my_function` is going to be exposed to other users as a library, this could be a convenience to these users. However, notice that this is only moving the verbosity from the main function to `my_function`. In fact, this is how the free-standing functions in **Matplot++** work.

## For contributors

<!-- --8<-- [start:contributors] -->
Write a function once, as a method of `axes_type` or `figure_type`. The free-standing version only finds the object, from its first argument or with `gca` or `gcf`, and forwards the other arguments to that method. This keeps both coding styles maintainable. A few older functions, such as `axis(equal)` and `view(x, y, z)`, still have their own code.

**Checked by:** review.
<!-- --8<-- [end:contributors] -->

## For users

<!-- --8<-- [start:users] -->
Like Matplotlib, Matplot++ has two coding styles that generate the same plot. Free-standing functions, such as `plot(y)`, work on the current axes of the [global figure registry][glossary], and are less verbose for small projects and quick tests. The object-oriented interface, such as `ax->plot(y)`, gives better control in large projects where we need to pass these objects around.
<!-- --8<-- [end:users] -->
