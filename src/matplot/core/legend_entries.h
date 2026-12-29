#ifndef MATPLOTPLUSPLUS_LEGEND_ENTRIES_H
#define MATPLOTPLUSPLUS_LEGEND_ENTRIES_H

#include <algorithm>
#include <matplot/axes_objects/labels.h>
#include <matplot/axes_objects/line.h>
#include <vector>

namespace matplot::detail {
    // Text and textbox frames draw like labels and lines, but never reserve
    // default legend titles. An explicit display name can still be shown.
    template <class T> struct text_annotation final : T {
        using T::T;
    };
    using annotation_label = text_annotation<class labels>;
    using annotation_frame = text_annotation<class line>;

    inline bool is_text_annotation(const axes_object_handle &child) {
        return dynamic_cast<const annotation_label *>(child.get()) ||
               dynamic_cast<const annotation_frame *>(child.get());
    }

    inline size_t
    legend_title_count(const std::vector<axes_object_handle> &children) {
        return children.size() -
               static_cast<size_t>(std::count_if(
                   children.begin(), children.end(), is_text_annotation));
    }
} // namespace matplot::detail

#endif
