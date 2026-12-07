#ifndef SPAN_HPP
#define SPAN_HPP

#include <iostream>
#include <cstdlib>
#include <climits>
#include <vector>
#include <ctime>

class Span{
private:
  size_t N;
  std::vector<int> vect;

public:
  Span(unsigned int n);
  Span(Span const &other);
  Span &operator=(Span const &other);
  ~Span();

  void addNumber(long n);
  void addNumbers(std::vector<int>::iterator first, std::vector<int>::iterator last);
  size_t shortestSpan();
  size_t longestSpan();
};

#endif 
