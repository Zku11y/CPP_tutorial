#include "Span.hpp"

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

void Span::addNumber(int n){
  if(vect.size() == N)
    throw std::runtime_error("Span reached maximum capacity."); 

  vect.push_back(n);
}

int Span::shortestSpan(){

  int shortest_span = INT_MAX;

  for(std::vector<int>::iterator it = vect.begin(); it != vect.end(); it++){
    for(std::vector<int>::iterator in_it = vect.begin(); in_it != vect.end(); in_it++){
      if(it == in_it) continue;

      if(*it >= *in_it && (*it - *in_it) < shortest_span)
        shortest_span = *it - *in_it;

      else if(*it < *in_it && (*in_it - *it) < shortest_span)
        shortest_span = *in_it - *it;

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

int Span::longestSpan(){

  int longest_span = 0;

  for(std::vector<int>::iterator it = vect.begin(); it != vect.end(); it++){
    for(std::vector<int>::iterator in_it = vect.begin(); in_it != vect.end(); in_it++){

      if(it == in_it) continue;

      if(*it >= *in_it && (*it - *in_it) > longest_span)
        longest_span = *it - *in_it;

      else if(*it < *in_it && (*in_it - *it) > longest_span)
        longest_span = *in_it - *it;
    }
  }
  return longest_span;
}
