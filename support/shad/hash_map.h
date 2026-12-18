#ifndef SHAD_HASH_MAP_H
#define SHAD_HASH_MAP_H

#include <cstddef>
#include <functional>
#include <initializer_list>
#include <iterator>
#include <type_traits>
#include <utility>

// The task and the standard iterator traits require these names.
// NOLINTBEGIN(readability-identifier-naming)
template <class KeyType, class ValueType, class Hash = std::hash<KeyType>>
class HashMap {
    using Entry = std::pair<const KeyType, ValueType>;

    template <bool is_const>
    class Iterator {
    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = Entry;
        using difference_type = std::ptrdiff_t;
        using reference = std::conditional_t<is_const, const Entry&, Entry&>;
        using pointer = std::conditional_t<is_const, const Entry*, Entry*>;

        Iterator();

        reference operator*() const;
        pointer operator->() const;
        Iterator& operator++();
        Iterator operator++(int);
        bool operator==(const Iterator& other) const;
    };

public:
    using iterator = Iterator<false>;
    using const_iterator = Iterator<true>;

    HashMap();
    explicit HashMap(const Hash& hash);

    template <class InputIterator>
    HashMap(InputIterator first, InputIterator last, const Hash& hash = Hash{});

    HashMap(std::initializer_list<std::pair<KeyType, ValueType>> entries,
            const Hash& hash = Hash{});
    HashMap(const HashMap& other);
    HashMap& operator=(const HashMap& other);
    ~HashMap();

    [[nodiscard]] std::size_t size() const;
    [[nodiscard]] bool empty() const;
    [[nodiscard]] Hash hash_function() const;

    void insert(const std::pair<KeyType, ValueType>& entry);
    void erase(const KeyType& key);
    void clear();

    iterator begin();
    const_iterator begin() const;
    iterator end();
    const_iterator end() const;
    iterator find(const KeyType& key);
    const_iterator find(const KeyType& key) const;

    ValueType& operator[](const KeyType& key);
    const ValueType& at(const KeyType& key) const;
};
// NOLINTEND(readability-identifier-naming)

#endif
