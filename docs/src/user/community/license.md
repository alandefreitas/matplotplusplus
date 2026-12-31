# License

The library is under the [MIT License](https://github.com/alandefreitas/matplotplusplus/blob/master/LICENSE). Some files of the repository have their own terms:

| Code | Location | License |
| --- | --- | --- |
| The library | `include`, `src` | [MIT](https://github.com/alandefreitas/matplotplusplus/blob/master/LICENSE) |
| [CImg](http://cimg.eu) | `external/cimg` | [CeCILL-C](http://www.cecill.info/licences/Licence_CeCILL-C_V1-en.html) or [CeCILL v2.1](http://www.cecill.info/licences/Licence_CeCILL_V2.1-en.html), you choose one |
| [nodesoup](https://github.com/olvb/nodesoup) | `external/nodesoup` | [Unlicense](https://github.com/olvb/nodesoup/blob/master/LICENSE) |
| Contour lines, adapted from [Matplotlib](https://github.com/matplotlib/matplotlib) | `include/matplot/util/contourc.h`, `src/matplot/util/contourc.cpp` | [Matplotlib License](https://github.com/alandefreitas/matplotplusplus/blob/master/external/licenses/matplotlib.txt) |
| Axis ticks, ported from [calcticks](https://www.mathworks.com/matlabcentral/fileexchange/30671-calcticks) by John Barber | `calcticks()` in `src/matplot/util/common.cpp` | [BSD 2-Clause](https://github.com/alandefreitas/matplotplusplus/blob/master/external/licenses/calcticks.txt) |
| World maps, from [Natural Earth](https://github.com/nvkelso/natural-earth-vector) | `src/matplot/util/world_map_*.cpp` | [Public domain](https://github.com/nvkelso/natural-earth-vector/blob/master/LICENSE.md) |
| `FindFilesystem.cmake`, from [CMakeCM](https://github.com/vector-of-bool/CMakeCM) | `utils/cmake` | [BSD 3-Clause](https://github.com/alandefreitas/matplotplusplus/blob/master/external/licenses/cmake.txt), named in its header |
| `ensure_build_type.cmake` and `config.h` | `utils/cmake/functions`, `include/matplot/detail` | [Boost Software License 1.0](https://www.boost.org/LICENSE_1_0.txt) |
| `FindFFTW.cmake`, from [layerlab](https://github.com/wjakob/layerlab) by Wenzel Jakob | `tools/cmake` | [BSD 2-Clause](https://github.com/alandefreitas/matplotplusplus/blob/master/external/licenses/layerlab.txt) |
| Changes to `FindFFTW.cmake`, from [findFFTW](https://github.com/egpbos/findFFTW) by Patrick Bos | `tools/cmake` | [BSD 3-Clause](https://github.com/alandefreitas/matplotplusplus/blob/master/external/licenses/findfftw.txt) |
| `FindOpenCV.cmake`, from [OpenCV](https://github.com/opencv/opencv) 2.4 to 3.x | `tools/cmake` | [BSD 3-Clause](https://github.com/alandefreitas/matplotplusplus/blob/master/external/licenses/opencv.txt) |
| Tags of the C++ standard library, from [cppreference-doc](https://github.com/PeterFeicht/cppreference-doc) | `docs/tagfiles` | [CC BY-SA 3.0 or GFDL 1.3](https://github.com/alandefreitas/matplotplusplus/blob/master/docs/tagfiles/LICENSE.txt) |

The CImg license is in the header of `CImg.h`. The copy of nodesoup has no license file, so the table gives the one of its repository.
