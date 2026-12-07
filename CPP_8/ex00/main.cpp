#include "easyfind.hpp"

int main(){
    
  int vect_size = 100000;
  int max_rand = 100000;

  std::srand(std::time(NULL));
  
  std::vector<int> a;
  std::list<int> b;
  const int values[] = {4, 7, 8, 12, 15};
  const std::deque<int> c(values, values + 5);
  
  for(int i = 0; i < vect_size; i++){
    a.push_back(i);
    b.push_back(i);
  }
  
  std::vector<int>::iterator it;
  std::list<int>::iterator lit;
  std::deque<int>::const_iterator fit;
  for(int i = 0; i < 3; i++){

    it = easyfind(a, (std::rand() % max_rand));
    lit = easyfind(b, (std::rand() % max_rand));
    fit = easyfind(c, 7);
    if(it == a.end())
      return (std::cerr << "Error: Couldn't find the number in vector.\n", 1);  
    std::cout << "Found it! your vector number is: " << *it << "\n";
    if(lit == b.end())
      return (std::cerr << "Error: Couldn't find the number in list.\n", 1);  
    std::cout << "Found it! your list number is: " << *lit << "\n";
    if(fit == c.end())
      return (std::cerr << "Error: Couldn't find the number in deque.\n", 1);  
    std::cout << "Found it! your deque number is: " << *fit << "\n";


  }
  return 0;
}
