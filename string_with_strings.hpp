#ifndef _STRING_WITH_STRINGS_HPP_
#define _STRING_WITH_STRINGS_HPP_

#include <string.h>
#include <string>
#include <stdint.h>

// _strhash()  user-literal to hash a string literal to a number in compile-time 
// constexpr inline uint32_t strhash(StringView sv);

namespace SwitchHashUtils 
{
    class StringView
    {
    public:
        StringView(const std::string& s) noexcept : _data(s.data()), _size(s.size()) {}
        constexpr StringView(const char* s, std::size_t n) noexcept : _data(s), _size(n) {}
        constexpr StringView(const char* s) noexcept : _data(s), _size(strlen(s)) {}

        constexpr size_t size() const { return _size; }
        constexpr char operator[](uint32_t i) const { return _data[i]; }

        const char* _data;
        size_t      _size;
    };

    constexpr bool isUpper(char c) {
        return (c >= 'A' && c <= 'Z');
    }
    constexpr char toLower(char c) {
        return isUpper(c) ? c + ('a' - 'A') : c;
    }

    constexpr inline
    uint32_t strhash_impl(StringView sv, int h = 0)
    {
        return (h == sv.size()) ? 5381 : (strhash_impl(sv, h+1)*33) ^ sv[h];
    }

    // --------------------------------
    // constexpr hash
    // --------------------------------
    constexpr inline
    uint32_t strhash(StringView sv)
    {
        return strhash_impl(sv, 0);
    }

    constexpr inline 
    uint32_t operator"" _strhash(const char* str, uint64_t size = 0) {
        return strhash(str);
    }

    // --------------------------------
    // case-insensitive string hash
    // --------------------------------
    constexpr inline
    uint32_t icasestrhash_impl(StringView sv, int h = 0)
    {
        return (h == sv.size()) ? 5381 : (icasestrhash_impl(sv, h+1)*33) ^ toLower(sv._data[h]);
    }

    constexpr inline
    uint32_t icasestrhash(StringView sv)
    {
        return icasestrhash_impl(sv, 0);
    }

    constexpr inline 
    uint32_t operator"" _icasestrhash(const char* str, uint64_t size = 0) {
        return icasestrhash(str);
    }

} //! SwitchHashUtils

#endif // _STRING_WITH_STRINGS_HPP_
