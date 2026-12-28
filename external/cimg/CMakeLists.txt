add_library(cimg INTERFACE)
if(MATPLOTPP_WITH_SYSTEM_CIMG)
  find_path(CIMG_INCLUDE_DIR CImg.h REQUIRED)
else()
  set(CIMG_INCLUDE_DIR ${CMAKE_CURRENT_SOURCE_DIR})
endif()
target_include_directories(cimg INTERFACE $<BUILD_INTERFACE:${CIMG_INCLUDE_DIR}>)

find_package(PkgConfig)

# The paths of these libraries are only valid in this machine, so the installed
# targets use Matplot++::cimg_dependencies instead. Matplot++Config.cmake
# creates it by finding the packages in MATPLOT_CIMG_PACKAGES again.
add_library(cimg_dependencies INTERFACE)
target_link_libraries(cimg INTERFACE
    $<BUILD_INTERFACE:cimg_dependencies>
    $<INSTALL_INTERFACE:Matplot++::cimg_dependencies>)

function(cimg_use_package package)
  target_link_libraries(cimg_dependencies INTERFACE ${${package}_LIBRARIES})
  foreach(include_dir ${${package}_INCLUDE_DIRS})
    target_include_directories(cimg INTERFACE $<BUILD_INTERFACE:${include_dir}>)
  endforeach()
  set_property(GLOBAL APPEND PROPERTY MATPLOT_CIMG_PACKAGES ${package})
endfunction()

# Add plugins for CImg library
# Future work: download some of these libraries with CPM instead of trying to find them
#              OR just move them to a subdirectory.
# Rationale: Some libraries, such as the JPG library, are very small (cost almost zero) and
#            too important to not have here by default.
#            Lots of optional packages are not a good idea in general.
#            It makes the library much less "packagable" (https://youtu.be/sBP17HQAQjk)
#            and much more difficult to make sure it works on multiple OSs
find_package(JPEG)
if(JPEG_FOUND)
  target_compile_definitions(cimg INTERFACE cimg_use_jpeg)
  cimg_use_package(JPEG)
endif()

find_package(TIFF)
if(TIFF_FOUND)
  target_compile_definitions(cimg INTERFACE cimg_use_tiff)
  cimg_use_package(TIFF)
endif()

find_package(ZLIB)
if(ZLIB_FOUND)
  find_package(PNG)
  if (PNG_FOUND)
    target_compile_definitions(cimg INTERFACE cimg_use_zlib cimg_use_png)
    cimg_use_package(PNG)
    cimg_use_package(ZLIB)
  endif ()
endif()

find_package(LAPACK)
if(LAPACK_FOUND)
  target_compile_definitions(cimg INTERFACE cimg_use_lapack)
  cimg_use_package(LAPACK)
endif()

find_package(BLAS)
if(BLAS_FOUND)
  target_compile_definitions(cimg INTERFACE cimg_use_blas)
  cimg_use_package(BLAS)
endif()

find_package(FFTW)
if(FFTW_FOUND)
  target_compile_definitions(cimg INTERFACE cimg_use_fftw3)
  cimg_use_package(FFTW)
endif()

if (NOT MATPLOTPP_WITH_OPENCV)
  message("CImg will not use OpenCV")
elseif (CMAKE_MODULE_PATH)
  find_package(OpenCV QUIET)
  if (OpenCV_FOUND)
    target_compile_definitions(cimg INTERFACE cimg_use_opencv)
    cimg_use_package(OpenCV)
  endif()
else()
  message("No CMAKE_MODULE_PATH path for OpenCV configured")
endif()


if(LIBAVCODEC_FOUND AND LIBAVFORMAT_FOUND AND LIBSWSCALE_FOUND AND LIBAVUTIL_FOUND)
  target_compile_definitions(cimg INTERFACE cimg_use_ffmpeg)
  target_include_directories(cimg INTERFACE ${LIBAVFORMAT_INCLUDE_DIRS} ${LIBAVFORMAT_INCLUDE_DIRS}/libavformat)
  target_include_directories(cimg INTERFACE ${LIBAVCODEC_INCLUDE_DIRS} ${LIBAVCODEC_INCLUDE_DIRS}/libavcodec )
  target_include_directories(cimg INTERFACE ${LIBSWSCALE_INCLUDE_DIRS} ${LIBSWSCALE_INCLUDE_DIRS}/libswscale)
  target_include_directories(cimg INTERFACE ${LIBAVUTIL_INCLUDE_DIRS} ${LIBAVUTIL_INCLUDE_DIRS}/libavutil )
  target_link_libraries(cimg INTERFACE ${LIBAVFORMAT_LIBRARIES} )
  target_link_libraries(cimg INTERFACE ${LIBAVCODEC_LIBRARIES} )
  target_link_libraries(cimg INTERFACE ${LIBSWSCALE_LIBRARIES} )
  target_link_libraries(cimg INTERFACE ${LIBAVUTIL_LIBRARIES} )
endif()

if(NOT WIN32)
  if (NOT APPLE)
    find_package(Threads REQUIRED)
    target_link_libraries(cimg INTERFACE ${CMAKE_THREAD_LIBS_INIT})
  endif()
  target_compile_definitions(cimg INTERFACE cimg_display=0)
else()
  target_compile_definitions(cimg INTERFACE cimg_display=2)
  target_link_libraries(cimg INTERFACE gdi32)
endif()

# Install (only necessary for static lib build)
if(MASTER_PROJECT AND NOT MATPLOTPP_BUILD_SHARED_LIBS)
  install(TARGETS cimg
      EXPORT Matplot++Targets)
endif()
