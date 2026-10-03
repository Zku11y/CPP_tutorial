#include "Array.hpp"
#include <iostream>
#include <string>
#include <exception>

int main()
{
    Array<int> empty;
    std::cout << "empty size: " << empty.size() << std::endl;

    Array<int> arr(5);

    for (unsigned int i = 0; i < arr.size(); i++)
        arr[i] = i;

    Array<int> copy(arr);

    std::cout << "arr[0]: " << arr[0] << std::endl;
    std::cout << "copy[0]: " << copy[0] << std::endl;

    Array<int> assigned;
    assigned = arr;

    std::cout << "arr[1]: " << arr[1] << std::endl;
    std::cout << "assigned[1]: " << assigned[1] << std::endl;

    Array<int> small(2);
    small[0] = 10;
    small[1] = 20;

    small = arr;

    std::cout << "small size: " << small.size() << std::endl;

    std::cout << "small values: ";
    for (unsigned int i = 0; i < small.size(); i++)
        std::cout << small[i] << " ";
    std::cout << std::endl;

    Array<int> emptyCopy(empty);
    std::cout << "emptyCopy size: " << emptyCopy.size() << std::endl;

    Array<int> something(5);
    something = empty;

    std::cout << "something size: " << something.size() << std::endl;

    const Array<int> constArr(arr);

    std::cout << "constArr[0]: " << constArr[0] << std::endl;
    std::cout << "constArr size: " << constArr.size() << std::endl;

    Array<int> defaultValues(5);

    std::cout << "defaultval values: ";
    for (unsigned int i = 0; i < defaultValues.size(); i++)
        std::cout << defaultValues[i] << " ";
    std::cout << std::endl;

    Array<std::string> strings(3);

    strings[0] = "hello";
    strings[1] = "13";
    strings[2] = "world";

    for (unsigned int i = 0; i < strings.size(); i++)
        std::cout << strings[i] << " ";
    std::cout << std::endl;

    try
    {
        arr[5] = 42;
    }
    catch (const std::exception &e)
    {
        std::cout << e.what() << std::endl;
    }

    try
    {
        arr[-1] = 42;
    }
    catch (const std::exception &e)
    {
        std::cout << e.what() << std::endl;
    }

    try
    {
        empty[0] = 1;
    }
    catch (const std::exception &e)
    {
        std::cout << e.what() << std::endl;
    }

    return 0;
}