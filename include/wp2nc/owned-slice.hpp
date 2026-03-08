#pragma once

// Std
#include <cstddef>
#include <memory>
#include <new>
#include <type_traits>
#include <utility>

namespace wp2nc {

namespace detail {

template <class T>
std::enable_if_t<std::is_default_constructible_v<T>, void>
DefaultConstructUninitializedRange(T *first, T *last) {
  for (; first != last; ++first) {
    new (first) T();
  }
}

// "Not allowed to call DefaultConstructUninitializedRange on a range "
// "of elements that are not default constructible"
template <class T>
std::enable_if_t<!std::is_default_constructible_v<T>, void>
DefaultConstructUninitializedRange(T *first, T *last) = delete;

template <class T>
std::enable_if_t<std::is_trivially_destructible_v<T>, void>
DestroyRange(T *first, T *last) {}

template <class T>
std::enable_if_t<!std::is_trivially_destructible_v<T>, void>
DestroyRange(T *first, T *last) {
  for (; first != last; ++first) {
    first->~T();
  }
}

} // namespace detail

struct UninitializedT {};
constexpr inline UninitializedT Uninitialized{};

template <class T> class OwnedSlice {
public:
  using value_type = T;

  using size_type = size_t;
  using difference_type = ptrdiff_t;

  using pointer = value_type *;
  using const_pointer = const value_type *;
  using reference = value_type &;
  using const_reference = const value_type &;

  using iterator = pointer;
  using const_iterator = const_pointer;

  OwnedSlice() = default;

  template <class U = T,
            std::enable_if_t<std::is_default_constructible_v<U>, int> = 0>
  constexpr OwnedSlice(size_t count, const UninitializedT & /* uninitialized */)
      : OwnedSlice(reinterpret_cast<T *>(::operator new(count * sizeof(T))),
                   count) {}

  template <class U = T,
            std::enable_if_t<std::is_default_constructible_v<U>, int> = 0>
  constexpr OwnedSlice(size_type count) : OwnedSlice(count, Uninitialized) {
    detail::DefaultConstructUninitializedRange(m_Ptr, m_Ptr + m_Size);
  }

  constexpr OwnedSlice(pointer ptr, size_type size) noexcept
      : m_Ptr(ptr), m_Size(size) {}

  constexpr OwnedSlice(OwnedSlice &&that) noexcept
      : m_Ptr(that.m_Ptr), m_Size(that.m_Size) {
    that.m_Ptr = nullptr;
    that.m_Size = 0;
  }

  constexpr OwnedSlice &operator=(OwnedSlice &&that) noexcept {
    using std::swap;
    if (this != std::addressof(that)) {
      swap(m_Ptr, that.m_Ptr);
      swap(m_Size, that.m_Size);
    }
    return *this;
  }

  constexpr ~OwnedSlice() {
    detail::DestroyRange(data(), data() + size());
    if (data()) {
      ::operator delete(data());
    }
  }

  constexpr pointer Release() noexcept {
    m_Size = 0;
    return std::exchange(m_Ptr, nullptr);
  }

  constexpr pointer Get() noexcept { return data(); }

  constexpr pointer data() noexcept { return m_Ptr; }
  constexpr const_pointer data() const noexcept { return m_Ptr; }

  constexpr size_type size() const noexcept { return m_Size; }

  constexpr iterator begin() noexcept { return iterator(data()); }
  constexpr iterator end() noexcept { return iterator(begin() + size()); }

  constexpr const_iterator begin() const noexcept {
    return const_iterator(data());
  }
  constexpr const_iterator end() const noexcept {
    return const_iterator(begin() + size());
  }

  constexpr auto cbegin() const noexcept { return begin(); }
  constexpr auto cend() const noexcept { return end(); }

private:
  pointer m_Ptr = nullptr;
  size_type m_Size = 0;
};

} // namespace wp2nc
