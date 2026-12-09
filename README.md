# switch_with_strings

A header-only C++11 library for using string literals in `switch` cases.

## Features

- **Header-only:** a single file (`string_with_strings.hpp`) that depends only on the standard library.
- **C++11:** works with `-std=c++11`. It doesn't need C++17
- **Compile-time case labels:** `"text"_strhash` is a `constexpr` value, so case labels cost nothing at runtime.
- **Collision check between cases:** if two case labels hash to the same value, the error is caught at compile-time

Try it online on [Compiler Explorer](https://godbolt.org/z/6hn53bqMe)!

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

## API

Everything is in the `SwitchHashUtils` namespace.

| Name | Description |
|---|---|
| `"text"_strhash` | User-defined literal. Hashes a string literal at compile time. Use it in `case` labels. |
| `uint32_t strhash(StringView sv)` | `constexpr` hash function. Works at compile time and at runtime. |

Since `StringView` converts implicitly, `strhash()` accepts all of these:

```cpp
std::string s = "One";
strhash(s);          // std::string
strhash("One");      // const char*
```

## Limitations

- **Input that collides with a case label.** Collisions between two case labels are caught at compile time.

  ```cpp
  case "Two"_strhash:
      if (Option == "Two") { /* ... */ }
      break;
  ```
  
- **Case-sensitive.** `"One"` and `"one"` are different cases.

## Compiler support

| Compiler | Flags | Status |
|---|---|---|
| GCC 4.7 | `-std=c++11` | Tested |

## License

MIT. See [LICENSE](LICENSE).
