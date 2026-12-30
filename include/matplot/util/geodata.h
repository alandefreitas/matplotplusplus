//
// Created by Alan Freitas on 20/07/20.
//

#ifndef MATPLOTPLUSPLUS_GEODATA_H
#define MATPLOTPLUSPLUS_GEODATA_H

#include <matplot/detail/config.h>
#include <string>
#include <vector>

namespace matplot {
    /** Borders of the countries at the 1:10m scale

        The data comes from Natural Earth. This is the scale with the most detail.

        @return Longitudes and latitudes of the points
    */
    MATPLOT_EXPORTS
    std::pair<std::vector<double>, std::vector<double>> &world_map_10m();
    /** Borders of the countries at the 1:50m scale

        The data comes from Natural Earth. This scale has medium detail.

        @return Longitudes and latitudes of the points
    */
    MATPLOT_EXPORTS
    std::pair<std::vector<double>, std::vector<double>> &world_map_50m();
    /** Borders of the countries at the 1:110m scale

        The data comes from Natural Earth. This is the scale with the least detail.

        @return Longitudes and latitudes of the points
    */
    MATPLOT_EXPORTS
    std::pair<std::vector<double>, std::vector<double>> &world_map_110m();

    /** Position and name of major world cities

        @return Longitudes, latitudes and names of the cities
    */
    MATPLOT_EXPORTS
    std::tuple<std::vector<double>, std::vector<double>,
               std::vector<std::string>> &
    world_cities();

    /** Position and name of major world cities whose names do not overlap

        @param min_x_distance_per_char Width of a character, in degrees
        @param min_y_distance Height of a name, in degrees
        @return Longitudes, latitudes and names of the cities
    */
    MATPLOT_EXPORTS
    std::tuple<std::vector<double>, std::vector<double>,
               std::vector<std::string>>
    world_cities(double min_x_distance_per_char, double min_y_distance);

    /** Short route through all cities

        The route goes from each city to the nearest one that is left, so it
        is not always the shortest route. The distance is the straight line
        in the units of `x` and `y`, so it is not in kilometers for longitudes
        and latitudes. The route is empty if `starting_city` is not the index
        of a city.

        @param x Horizontal position of each city
        @param y Vertical position of each city
        @param starting_city Index of the first city of the route
        @return Horizontal and vertical positions in the order of the route
    */
    MATPLOT_EXPORTS
    std::tuple<std::vector<double>, std::vector<double>>
    greedy_tsp(const std::vector<double> &x, const std::vector<double> &y,
               size_t starting_city = 0);

    /** Short route through all cities, with the index of each city

        The route is the same as in `greedy_tsp`.

        @param x Horizontal position of each city
        @param y Vertical position of each city
        @param starting_city Index of the first city of the route
        @return Horizontal positions, vertical positions and indices of the
        cities in the order of the route
    */
    MATPLOT_EXPORTS
    std::tuple<std::vector<double>, std::vector<double>, std::vector<size_t>>
    greedy_tsp_with_idx(const std::vector<double> &x,
                        const std::vector<double> &y, size_t starting_city = 0);

    /** Labels that do not overlap the ones before them

        For example, use it before `text` when many names are close to each
        other.

        @param x Left end of each label
        @param y Vertical position of each label
        @param names Text of each label
        @param min_x_distance_per_char Width of a character
        @param min_y_distance Height of a label
        @return Horizontal positions, vertical positions and texts of the
        labels that are left
    */
    MATPLOT_EXPORTS
    std::tuple<std::vector<double>, std::vector<double>,
               std::vector<std::string>>
    clear_overlapping_labels(const std::vector<double> &x,
                             const std::vector<double> &y,
                             const std::vector<std::string> &names,
                             double min_x_distance_per_char,
                             double min_y_distance);

} // namespace matplot

#endif // MATPLOTPLUSPLUS_GEODATA_H
