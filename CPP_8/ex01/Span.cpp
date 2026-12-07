#include "Span.hpp"
#include <algorithm>
#include <cstdlib>

Span::Span(unsigned int n): N(n){
  
}

Span::Span(Span const &other): N(other.N), vect(other.vect){
  
}

Span &Span::operator=(Span const &other){
  if(this != &other){
    std::vector<int> tmp;
    tmp.swap(vect);
    vect = other.vect;
    N = other.N;
  }

  return *this;
}

Span::~Span(){

}

void Span::addNumber(long n){
  if(vect.size() == N)
    throw std::runtime_error("Span reached maximum capacity."); 
  if(n > INT_MAX)
    throw std::runtime_error("Number is bigger than INT_MAX."); 
  if(n < INT_MIN)
    throw std::runtime_error("Number is smaller than INT_MIN."); 
  
  vect.push_back(n);
}

size_t Span::shortestSpan(){

  size_t shortest_span = UINT_MAX;

  if(vect.size() < 2)
    throw std::runtime_error("Can't compare with less than 2 numbers."); 

  for(std::vector<int>::iterator it = vect.begin(); it != vect.end(); it++){
    for(std::vector<int>::iterator in_it = vect.begin(); in_it != vect.end(); in_it++){
      if(it == in_it) continue;

      size_t gap = static_cast<size_t>(std::max(*it, *in_it)) - static_cast<size_t>(std::min(*it, *in_it));

      if (gap < shortest_span)
          shortest_span = gap;

      if(shortest_span == 0)
        return shortest_span;
    }
  }
  return shortest_span;
}

void Span::addNumbers(std::vector<int>::iterator first, std::vector<int>::iterator last){
  if(std::distance(first, last) + vect.size() > N)
    throw std::runtime_error("Requested range bigger than Span's maximum capacity."); 
  
  vect.insert(vect.end(), first, last);    
}

size_t Span::longestSpan(){

  if(vect.size() < 2)
    throw std::runtime_error("Can't compare with less than 2 numbers."); 

  std::vector<int>::iterator smallest = std::min_element(vect.begin(), vect.end());
  std::vector<int>::iterator biggest = std::max_element(vect.begin(), vect.end());

  if(smallest == biggest)
    return 0;

  return static_cast<unsigned int>(*biggest) - static_cast<unsigned int>(*smallest);
}
