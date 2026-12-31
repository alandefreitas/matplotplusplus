//
// Created by Alan Freitas on 2020-07-05.
//

#ifndef MATPLOTPLUSPLUS_TYPE_TRAITS_H
#define MATPLOTPLUSPLUS_TYPE_TRAITS_H

#include <cstddef>
#include <iterator>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>
#include <vector>

namespace matplot {
    namespace detail {
        /** Type without its reference and its `const`, where an array does not
            become a pointer

            @tparam T Type to change
        */
        template <typename T>
        using remove_cvref_t = std::remove_cv_t<std::remove_reference_t<T>>;

        /** The type of the elements of a range

            @tparam C Type of the range
        */
        template <typename C>
        using range_value_t =
            remove_cvref_t<decltype(*std::begin(std::declval<const C &>()))>;
    } // namespace detail

    /** Whether a range-based `for` works with a type

        @tparam C Type to check
    */
    template <typename C, typename = void>
    struct is_iterable : std::false_type {};

    /** Whether a range-based `for` works with a type: it does, because the type
        has a beginning and an end

        @tparam C Type to check, such as `std::vector<double>` or `double[3]`
    */
    template <typename C>
    struct is_iterable<
        C, std::void_t<detail::range_value_t<C>,
                       decltype(std::end(std::declval<const C &>()))>>
        : std::true_type {};

    template <typename C> constexpr bool is_iterable_v = is_iterable<C>::value;

    /** Whether a type is text of any character type

        @tparam C Type to check, such as `std::string` or `std::wstring_view`
    */
    template <typename C, typename = void> struct is_text : std::false_type {};

    /** Whether a type is text: the types with the traits of a string

        @tparam C Type to check
    */
    template <typename C>
    struct is_text<C, std::void_t<typename C::traits_type, decltype(C::npos)>>
        : std::true_type {};

    /** Whether a type is text: an array of characters, such as a literal

        @tparam T Type of the characters
        @tparam N Number of characters
    */
    template <typename T, std::size_t N>
    struct is_text<T[N]>
        : std::bool_constant<
              std::is_same_v<T, char> || std::is_same_v<T, wchar_t> ||
#ifdef __cpp_char8_t
              std::is_same_v<T, char8_t> ||
#endif
              std::is_same_v<T, char16_t> || std::is_same_v<T, char32_t>> {
    };

    /** The type of the elements of a range, or `void`

        @tparam C Type of the range
    */
    template <typename C, typename = void> struct value_type_of {
        /** No type, because this is not a range */
        using type = void;
    };

    /** The type of the elements of a range

        @tparam C Type of the range
    */
    template <typename C>
    struct value_type_of<C, std::void_t<detail::range_value_t<C>>> {
        /** Type of the elements */
        using type = detail::range_value_t<C>;
    };

    template <typename C>
    constexpr bool has_iterable_value_type_v =
        is_iterable_v<typename value_type_of<C>::type>;

    /** Whether a type is text or a list of text, not a list of numbers

        @tparam C Type to check, such as `std::vector<std::string>`
    */
    template <typename C>
    constexpr bool is_text_or_texts_v =
        is_text<C>::value || std::is_convertible_v<C, std::string_view> ||
        is_text<typename value_type_of<C>::type>::value ||
        std::is_convertible_v<typename value_type_of<C>::type, const char *>;

    // Something like std::vector<double>, but not a string, such as a line spec
    template <class C>
    struct is_iterable_value
        : public std::integral_constant<
              bool, is_iterable_v<C> && !has_iterable_value_type_v<C> &&
                        !is_text_or_texts_v<C>> {};

    template <typename C>
    constexpr bool is_iterable_value_v = is_iterable_value<C>::value;

    // Something like std::vector<std::vector<double>>
    template <class C>
    struct is_iterable_iterable
        : public std::integral_constant<
              bool, is_iterable_v<C> && has_iterable_value_type_v<C> &&
                        !is_text_or_texts_v<C>> {};

    template <typename C>
    constexpr bool is_iterable_iterable_v = is_iterable_iterable<C>::value;

    template <class T>
    using is_string =
        std::integral_constant<bool,
                               std::is_same_v<std::decay_t<T>, std::string> &&
                                   std::is_convertible_v<T, std::string>>;

    template <typename C> constexpr bool is_string_v = is_string<C>::value;

    template <typename> struct is_pair : std::false_type {};

    template <typename T, typename U>
    struct is_pair<std::pair<T, U>> : std::true_type {};

    template <typename T> constexpr bool is_pair_v = is_pair<T>::value;

    template <class C>
    struct is_iterable_pair
        : public std::integral_constant<
              bool, is_iterable_v<C> && !has_iterable_value_type_v<C> &&
                        is_pair_v<typename value_type_of<C>::type>> {};

    template <typename C>
    constexpr bool is_iterable_pair_v = is_iterable_pair<C>::value;

    template <typename> struct is_vector : std::false_type {};

    template <typename T, typename U>
    struct is_vector<std::vector<T, U>> : std::true_type {};

    template <typename> struct is_initializer_list : std::false_type {};

    template <typename T>
    struct is_initializer_list<std::initializer_list<T>> : std::true_type {};

    template <typename T> struct first_type_if_pair { using type = T; };

    template <typename T, typename U>
    struct first_type_if_pair<std::pair<T, U>> {
        using type = T;
    };

    // also tried this, but it didn't help
    template <typename T, typename U>
    struct first_type_if_pair<std::pair<const T, U>> {
        using type = T;
    };

    template <typename T> struct second_type_if_pair { using type = T; };

    template <typename T, typename U>
    struct second_type_if_pair<std::pair<T, U>> {
        using type = U;
    };

    // also tried this, but it didn't help
    template <typename T, typename U>
    struct second_type_if_pair<std::pair<const T, U>> {
        using type = U;
    };

    template <typename ITERABLE> struct iterable_traits {
        using container_type = ITERABLE;
        using iterator_type = decltype(std::declval<container_type>().begin());
        using value_type = typename std::remove_reference<decltype(
            std::declval<iterator_type>().operator*())>::type;
        static constexpr bool is_map = is_pair<value_type>::value;
        using key_type =
            std::conditional_t<is_map, typename value_type::first_type,
                               value_type>;
        using mapped_type =
            std::conditional_t<is_map, typename value_type::second_type,
                               value_type>;
    };
} // namespace matplot

#endif // MATPLOTPLUSPLUS_TYPE_TRAITS_H
