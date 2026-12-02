#ifndef EASYFIND_HPP
#define EASYFIND_HPP

#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <ctime>

template <typename T>
typename T::iterator easyfind(T &a, int b){  
  typename T::iterator it = std::find(a.begin(), a.end(), b);      
  return it;
}

template <typename T>
typename T::iterator easyfind(T const &a, int b){  
  typename T::iterator it = std::find(a.begin(), a.end(), b);      
  return it;
}

#endif
