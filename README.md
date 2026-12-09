# switch_with_strings

A header-only C++11 library for using string literals in `switch` cases. Matching can be case-sensitive or case-insensitive.

## Features

- **Header-only:** a single file (`string_with_strings.hpp`) that depends only on the standard library.
- **C++11:** works with `-std=c++11`. It doesn't need C++17.
- **Compile-time case labels:** `"text"_strhash` is a `constexpr` value, so case labels cost nothing at runtime.
- **Case-insensitive option:** with `"text"_icasestrhash` and `icasestrhash()`, `"One"`, `"ONE"` and `"one"` reach the same case.
- **Collision check between cases:** if two case labels hash to the same value, the error is caught at compile time.

Try it online on [Compiler Explorer](https://godbolt.org/z/jbYqq4x61)!

## Quick start

Copy `string_with_strings.hpp` into your project and include it:

```cpp
#include "string_with_strings.hpp"
#include <stdio.h>
#include <string>

int main()
{
    using namespace SwitchHashUtils;

    std::string Option = "Two";

    switch (strhash(Option))
    {
        case "One"_strhash:
            printf("'One' option\n");
            break;
        case "Two"_strhash:
            printf("'Two' option\n");
            break;
        case "Third"_strhash:
            printf("'Third' option\n");
            break;
        default:
            printf("Unknown option\n");
            break;
    }

    return 0;
}
```

Build and run:

```bash
g++ -std=c++11 -Wall main.cpp -o main
./main
# 'Two' option
```

## Case-insensitive matching

Hash the value with `icasestrhash()` and write the case labels with `_icasestrhash`:

```cpp
std::string Option = "ONE";

switch (icasestrhash(Option))
{
    case "One"_icasestrhash:
        printf("'One' icase option\n");
        break;
    case "Two"_icasestrhash:
        printf("'Two' icase option\n");
        break;
    case "Third"_icasestrhash:
        printf("'Third' icase option\n");
        break;
    default:
        printf("Unknown option\n");
        break;
}
// 'One' icase option
```

`"ONE"`, `"One"` and `"one"` all reach the same case. Because `"One"_icasestrhash` and `"ONE"_icasestrhash` have the same value, putting both labels in one `switch` causes a compile error (duplicate case value).

## API

Everything is in the `SwitchHashUtils` namespace.

| Name | Description |
|---|---|
| `"text"_strhash` | User-defined literal. Hashes a string literal at compile time. Use it in `case` labels. |
| `uint32_t strhash(StringView sv)` | Case-sensitive `constexpr` hash function. Works at compile time and at runtime. |
| `"text"_icasestrhash` | Case-insensitive version of `_strhash`. |
| `uint32_t icasestrhash(StringView sv)` | Case-insensitive version of `strhash()`. |

`StringView` converts implicitly, so both functions accept a `std::string` or a `const char*`:

```cpp
std::string s = "One";
strhash(s);           // std::string
strhash("One");       // const char*
icasestrhash(s);      // std::string
icasestrhash("One");  // const char*
```

## Limitations

- **Use the matching pair.** Use `strhash()` with `_strhash` labels and `icasestrhash()` with `_icasestrhash` labels. If you mix them, the code still compiles but matches the wrong inputs. For example, `strhash(Option)` against `"One"_icasestrhash` only matches when `Option` is exactly `"one"`.
- **Input that collides with a case label.** Collisions between two case labels are caught at compile time. A runtime string that isn't one of your cases can still, rarely, have the same hash as a case label and take that branch. When exact matching matters, also compare the string inside the case:

  ```cpp
  case "Two"_strhash:
      if (Option == "Two") { /* ... */ }
      break;
  ```

## Compiler support

| Compiler | Flags | Status |
|---|---|---|
| GCC 4.7 | `-std=c++11` | Tested |

## License

MIT. See [LICENSE](LICENSE).
