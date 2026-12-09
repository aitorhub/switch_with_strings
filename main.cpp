#include "string_with_strings.hpp"
#include <stdio.h>

int main()
{
    using namespace SwitchHashUtils;

    std::string Option = "Two";

    switch (strhash(Option))
    {
        case "One"_strhash:
            printf("'One' option \n"); break;
        case "Two"_strhash:
            printf("'Two' option \n"); break;
        case "Third"_strhash:
            printf("'Third' option \n"); break;
        default:
            printf("hash option \n");
            break;
    }

    Option = "ONE";
    switch (icasestrhash(Option))
    {
        case "One"_icasestrhash:
            printf("'One' icase option \n"); break;
        case "Two"_icasestrhash:
            printf("'Two' icase option \n"); break;
        case "Third"_icasestrhash:
            printf("'Third' icase option \n"); break;
        default:
            printf("unknown hash option \n");
            break;
    }

    return 0;
}
