//
// Created by Alan Freitas on 2020-07-05.
//

#ifndef MATPLOTPLUSPLUS_TYPE_TRAITS_H
#define MATPLOTPLUSPLUS_TYPE_TRAITS_H

#include <string>
#include <string_view>
#include <type_traits>
#include <vector>

namespace matplot {
    template <typename C> struct is_iterable {
        typedef long false_type;
        typedef char true_type;

        template <class T> static false_type check(...);
        template <class T>
        static true_type check(int, typename T::const_iterator = C().end());

        enum { value = sizeof(check<C>(0)) == sizeof(true_type) };
    };

    template <typename C> constexpr bool is_iterable_v = is_iterable<C>::value;

    template <typename C> struct has_value_type {
        typedef long false_type;
        typedef char true_type;

        template <class T> static false_type check(...);
        template <class T>
        static true_type check(int, typename T::value_type = *C().begin());

        enum { value = sizeof(check<C>(0)) == sizeof(true_type) };
    };

    template <typename C>
    constexpr bool has_value_type_v = has_value_type<C>::value;

    template <typename C> struct has_iterable_value_type {
        typedef long false_type;
        typedef char true_type;

        template <class T> static false_type check(...);
        template <class T>
        static true_type
        check(int,
              typename T::value_type::value_type = *(C().begin()->begin()));

        enum { value = sizeof(check<C>(0)) == sizeof(true_type) };
    };

    template <typename C>
    constexpr bool has_iterable_value_type_v =
        has_iterable_value_type<C>::value;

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

    /** The type of the values of a container

        @tparam C Type of the container
    */
    template <typename C, typename = void> struct value_type_of {
        /** No type, because the container has no value type */
        using type = void;
    };

    /** The type of the values of a container with a value type

        @tparam C Type of the container
    */
    template <typename C>
    struct value_type_of<C, std::void_t<typename C::value_type>> {
        /** Type of the values */
        using type = typename C::value_type;
    };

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
                        is_pair_v<typename C::value_type>> {};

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
