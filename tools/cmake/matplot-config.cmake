# The package `matplot` is the package `Matplot++` under a second name, which
# makes the variable `matplot_ROOT` valid in every shell
include("${CMAKE_CURRENT_LIST_DIR}/../Matplot++/Matplot++Config.cmake")

# The package has no components, so a required one is refused under this name too
check_required_components(matplot)
