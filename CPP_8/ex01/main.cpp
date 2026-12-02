#include "Span.hpp"

int main()
{
  try{
    std::srand(std::time(NULL));
    
    Span sp = Span(200000);
    sp.addNumber(6);
    sp.addNumber(3);
    sp.addNumber(17);
    sp.addNumber(9);
    sp.addNumber(11);
    std::cout << "Manual addition of numbers...\n";
    std::cout << sp.shortestSpan() << std::endl;
    std::cout << sp.longestSpan() << "\n\n";

    int max_num = 100000;
    int max_rand = 100000;
    std::vector<int> nbs;
    for(int i = 0; i < max_num; i++){
      nbs.push_back(std::rand() % max_rand + 1);
    }

    sp.addNumbers(nbs.begin(), nbs.end());    
    std::cout << "Adding a range of numbers...\n";
    std::cout << sp.shortestSpan() << std::endl;
    std::cout << sp.longestSpan() << std::endl;
  }catch(std::exception &e){
    std::cout << e.what() << std::endl;
  }
  return 0;
}
