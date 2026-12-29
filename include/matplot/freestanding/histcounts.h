//
// Created by Alan Freitas on 10/08/20.
//

#ifndef MATPLOTPLUSPLUS_HISTCOUNTS_H
#define MATPLOTPLUSPLUS_HISTCOUNTS_H

#include <vector>

#include <matplot/axes_objects/histogram.h>

namespace matplot {
    /** Histogram counts for data with custom binning and normalization

        @param data Values to count
        @param binning_alg Rule used to choose the bin edges (default:
        automatic)
        @param normalization_alg Rule used to normalize the counts
        (default: count)
        @return Pair with the normalized values of each bin and the bin
        edges
    */
    MATPLOT_EXPORTS
    std::pair<std::vector<double>, std::vector<double>>
    histcounts(const std::vector<double> &data,
               enum histogram::binning_algorithm binning_alg =
                   histogram::binning_algorithm::automatic,
               enum histogram::normalization normalization_alg =
                   histogram::normalization::count);

    /** Histogram counts for data with automatic binning

        The bin edges are chosen with the automatic binning algorithm,
        which uses Scott's rule or the integers rule.

        @param data Values to count
        @param normalization_alg Rule used to normalize the counts
        @return Pair with the normalized values of each bin and the bin
        edges
    */
    MATPLOT_EXPORTS
    std::pair<std::vector<double>, std::vector<double>>
    histcounts(const std::vector<double> &data,
               enum histogram::normalization normalization_alg);

    /** Histogram counts for data with a fixed number of bins

        The bin edges are rounded around the data range to values suitable
        for the plot, so the number of bins can differ from nbins.

        @param data Values to count
        @param nbins Target number of bins
        @param normalization_alg Rule used to normalize the counts
        (default: count)
        @return Pair with the normalized values of each bin and the bin
        edges
    */
    MATPLOT_EXPORTS
    std::pair<std::vector<double>, std::vector<double>>
    histcounts(const std::vector<double> &data, size_t nbins,
               enum histogram::normalization normalization_alg =
                   histogram::normalization::count);

    /** Histogram counts for data with fixed bin edges

        @param data Values to count
        @param edges Edges of the bins
        @param normalization_alg Rule used to normalize the counts
        (default: count)
        @return Normalized value of each bin, with one value for each pair
        of adjacent edges
    */
    MATPLOT_EXPORTS
    std::vector<double>
    histcounts(const std::vector<double> &data,
               const std::vector<double> &edges,
               enum histogram::normalization normalization_alg =
                   histogram::normalization::count);

    /** Normalize the counts of a two dimensional histogram

        The counts are divided or accumulated according to the normalization
        algorithm. The edges give the bin widths for the count_density and pdf
        algorithms, and data_size is the total number of points in the data.
        The cumulative values of a bin add all bins up to it along both axes.
        Without counts, the result is empty.

        @param bin_count Counts per bin, with one row per x bin and one
        column per y bin
        @param xbin_edges Edges of the bins along the x axis
        @param ybin_edges Edges of the bins along the y axis
        @param data_size Number of points in the original data
        @param normalization_algorithm Rule used to normalize the counts
        @return Normalized values per bin, with the same dimensions as
        bin_count
    */
    MATPLOT_EXPORTS
    std::vector<std::vector<double>>
    histnormalize2(const std::vector<std::vector<size_t>> &bin_count,
                   const std::vector<double> &xbin_edges,
                   const std::vector<double> &ybin_edges, size_t data_size,
                   enum histogram::normalization normalization_algorithm);

    /** Count the points of two data series in bins defined by x and y edges

        When one of the vectors is longer, its extra values are ignored. Each
        point (x_data[i], y_data[i]) is placed in the bin whose x edges contain
        x_data[i] and whose y edges contain y_data[i]. Points outside the edges
        are not counted. The counts are then normalized.

        @param x_data X coordinate of each point
        @param y_data Y coordinate of each point, paired with x_data by index
        @param x_edges Edges of the bins along the x axis
        @param y_edges Edges of the bins along the y axis
        @param normalization_algorithm Rule used to normalize the counts
        (default: count)
        @return Normalized counts per bin, with one row per x bin and one
        column per y bin
    */
    MATPLOT_EXPORTS
    std::vector<std::vector<double>> histcounts2(
        const std::vector<double> &x_data, const std::vector<double> &y_data,
        const std::vector<double> &x_edges, const std::vector<double> &y_edges,
        enum histogram::normalization normalization_algorithm =
            histogram::normalization::count);
} // namespace matplot

#endif // MATPLOTPLUSPLUS_HISTCOUNTS_H
