# Updating the bins

A histogram can be changed after it is drawn. Each call to `num_bins` in the loop regroups the same data, from 40 narrow bins down to 5 wide ones.

![Updating the bins](../../../user/examples/data_distribution/histogram/histogram_12.svg)

```cpp title="examples/gallery/data_distribution/histogram/histogram_12.cpp"
--8<-- "examples/gallery/data_distribution/histogram/histogram_12.cpp"
```
