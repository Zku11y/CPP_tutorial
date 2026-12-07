#ifndef EASYFIND_HPP
#define EASYFIND_HPP

#include <iostream>
#include <vector>
#include <list>
#include <deque>
#include <algorithm>
#include <cstdlib>
#include <ctime>

template <typename T>
typename T::iterator easyfind(T &a, int b){  
  return std::find(a.begin(), a.end(), b);      
}

template <typename T>
typename T::const_iterator easyfind(T const &a, int b){  
  return std::find(a.begin(), a.end(), b);      
}

#endif
