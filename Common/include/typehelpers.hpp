#include "texture2d.hpp"
#include <tuple>
#include <type_traits>

// Repeat tuple
template <typename T, size_t... Is>
using RemoveIs = T;

template <typename T, class Sequence>
struct RepeatTypeTuple;

template <typename T, size_t... Is>
struct RepeatTypeTuple<T, std::index_sequence<Is...>> {
    using type = std::tuple<RemoveIs<T, Is>...>;
};

template <class T, size_t N>
using RepeatTypeTuple_t = RepeatTypeTuple<T, std::make_index_sequence<N>>::type;

// Mapped containers
template <template <size_t> class TypeMapper,
          template <class...> class ContainerT, class Sequence>
struct TupleOfContainersOfMappedSequence;

template <template <size_t> class TypeMapper,
          template <class...> class ContainerT, size_t... Is>
struct TupleOfContainersOfMappedSequence<TypeMapper, ContainerT,
                                         std::index_sequence<Is...>> {
    using type = std::tuple<ContainerT<typename TypeMapper<Is>::type>...>;
};

template <template <size_t> class TypeMapper,
          template <class...> class ContainerT, size_t Count>
struct TupleOfMappedContainers {
    using type = TupleOfContainersOfMappedSequence<
      TypeMapper, ContainerT, std::make_index_sequence<Count>>::type;
};

template <template <size_t> class TypeMapper,
          template <class...> class ContainerT, size_t Count>
using TupleOfMappedContainers_t
  = TupleOfMappedContainers<TypeMapper, ContainerT, Count>::type;
